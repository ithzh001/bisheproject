import subprocess
import logging
import os
import csv, json

logger = logging.getLogger(__name__)

CONVERTER_PATH = os.getenv("CONVERTER_PATH", "./converter")
OVERFLOWTRUTH_PATH = os.getenv("OVERFLOWTRUTH_PATH", "./overflowtruth")
ANALYZER_PATH = os.getenv("ANALYZER_PATH", "./flow_analyzer")

def run_executable(exec_path: str, args: list, timeout: int = 300) -> subprocess.CompletedProcess:
    """安全地调用外部可执行文件"""
    cmd = [exec_path] + args
    logger.info(f"执行: {' '.join(cmd)}")
    try:
        result = subprocess.run(
            cmd,
            capture_output=True,
            text=True,
            timeout=timeout,
            check=True
        )
        logger.info(f"成功, stdout前200字符: {result.stdout[:200]}")
        return result
    except subprocess.CalledProcessError as e:
        logger.error(f"返回码 {e.returncode}, stderr: {e.stderr}")
        raise RuntimeError(f"执行失败: {e.stderr}")
    except subprocess.TimeoutExpired:
        logger.error("执行超时")
        raise RuntimeError("执行超时")
    except FileNotFoundError:
        logger.error(f"找不到文件: {exec_path}")
        raise RuntimeError(f"可执行文件不存在: {exec_path}")

def convert_pcap_to_dat(pcap_path: str, output_dir: str = "uploads") -> str:
    """调用 converter 将 pcap 转为 dat (21字节格式)，返回 dat 路径"""
    base_name = os.path.splitext(os.path.basename(pcap_path))[0]
    dat_path = os.path.join(output_dir, f"{base_name}.dat")
    os.makedirs(output_dir, exist_ok=True)

    run_executable(CONVERTER_PATH, [pcap_path, dat_path, "21"])

    if not os.path.exists(dat_path):
        raise RuntimeError(f"转换后未生成 dat 文件: {dat_path}")

    logger.info(f"转换成功: {dat_path}")
    return dat_path


def generate_truth_csv(dat_path, csv_dir="uploads/truth"):
    os.makedirs(csv_dir, exist_ok=True)
    base_name = os.path.splitext(os.path.basename(dat_path))[0]
    csv_path = os.path.join(csv_dir, f"{base_name}_truth.csv")
    run_executable(OVERFLOWTRUTH_PATH, [dat_path, csv_path])
    if not os.path.exists(csv_path):
        raise RuntimeError(f"真值 CSV 未生成: {csv_path}")
    return csv_path


# 编译
def compile_cpp(source_files: list, output_path: str, include_dirs: list = None, libraries: list = None,
                flags: list = None) -> str:
    """
    编译 C++ 源文件，返回编译好的可执行文件路径。
    source_files: 源文件路径列表 (相对路径会相对于项目根目录)
    output_path: 输出可执行文件路径
    include_dirs: 头文件搜索路径列表
    libraries: 链接库列表 (如 ['pcap'])
    flags: 额外编译选项列表
    """
    cmd = ["g++", "-std=c++17", "-O3"]

    if include_dirs:
        for d in include_dirs:
            cmd.extend(["-I", d])

    if flags:
        cmd.extend(flags)

    cmd.extend(["-o", output_path])
    cmd.extend(source_files)

    if libraries:
        cmd.extend([f"-l{lib}" for lib in libraries])

    logger.info(f"编译命令: {' '.join(cmd)}")

    result = subprocess.run(cmd, capture_output=True, text=True)
    if result.returncode != 0:
        raise RuntimeError(f"编译失败:\n{result.stderr}")

    if not os.path.exists(output_path):
        raise RuntimeError(f"编译后未生成可执行文件: {output_path}")

    # 赋予执行权限
    os.chmod(output_path, 0o755)

    logger.info(f"编译成功: {output_path}")
    return output_path


# 预定义各模块的编译规则（方便统一管理）

def compile_overflowtruth():
    """编译 overflowtruth (真值生成器)"""
    return compile_cpp(
        source_files=["cpp_src/overflowtruth.cpp"],
        output_path="./overflowtruth"
    )


def compile_flow_analyzer():
    """编译 flow_analyzer (生产版分析器，待加入)"""
    return compile_cpp(
        source_files=[
            "cpp_src/analyzer_main.cpp",
            "cpp_src/src/Stage1.cpp",
            "cpp_src/src/Stage2.cpp",
            "cpp_src/src/Stage3.cpp"
        ],
        output_path="./flow_analyzer",
        include_dirs=["cpp_src/include"],
    )


# 一键全编译
def compile_all():
    results = {}
    for name, func in [
        ("overflowtruth", compile_overflowtruth),
        ("flow_analyzer", compile_flow_analyzer)
    ]:
        try:
            func()
            results[name] = "success"
        except Exception as e:
            results[name] = f"failed: {e}"
    return results



def analyze_dat(dat_path: str) -> dict:
    """调用 flow_analyzer 进行超速检测，返回解析后的 JSON"""
    result = run_executable(ANALYZER_PATH, [dat_path])
    output = result.stdout.strip()
    # 如果输出包含多行，找到第一个 '{' 和最后一个 '}' 之间的内容
    start = output.find('{')
    end = output.rfind('}')
    if start != -1 and end != -1:
        json_str = output[start:end+1]
    else:
        raise RuntimeError(f"flow_analyzer 输出无有效 JSON")
    return json.loads(json_str)

def evaluate_detection(truth_csv: str, detected_flows: list) -> dict:
    """将检测结果与真值 CSV 比对，计算评估指标"""
    # 读取真值流集合
    ground_truth = set()
    with open(truth_csv, 'r') as f:
        reader = csv.reader(f)
        next(reader)  # 跳过表头
        for row in reader:
            if row and row[2] == 'YES':
                ground_truth.add(row[0])  # FlowID

    detected_set = set(detected_flows)
    tp = len(ground_truth & detected_set)
    fp = len(detected_set - ground_truth)
    fn = len(ground_truth - detected_set)

    recall = tp / len(ground_truth) if ground_truth else 0.0
    precision = tp / len(detected_set) if detected_set else 0.0
    f1 = 2 * recall * precision / (recall + precision) if (recall + precision) > 0 else 0.0

    return {
        "total_gt": len(ground_truth),
        "total_detected": len(detected_set),
        "true_positives": tp,
        "false_positives": fp,
        "false_negatives": fn,
        "recall": recall,
        "precision": precision,
        "f1_score": f1
    }