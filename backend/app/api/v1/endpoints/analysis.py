import os
import uuid
import json
from datetime import datetime

from fastapi import APIRouter, Depends, HTTPException, UploadFile, File, BackgroundTasks, Request
from sqlalchemy.orm import Session
from app.api.v1.deps import get_current_user
from app.models.user import User
from app.models.analysis import AnalysisResult
from app.schemas.analysis import AnalysisResponse, AnalysisDetail
from app.db.session import get_db, SessionLocal
from app.services.analysis import run_cpp_analysis

from app.services.cpp_tools import convert_pcap_to_dat, generate_truth_csv, analyze_dat, evaluate_detection

router = APIRouter()
UPLOAD_DIR = "uploads"
os.makedirs(UPLOAD_DIR, exist_ok=True)

import logging
logger = logging.getLogger(__name__)

def process_analysis(analysis_id: int, file_path: str):

    logger.error(f"========= process_analysis 开始执行: {analysis_id}, {file_path} =========")

    db = SessionLocal()
    try:
        rec = db.query(AnalysisResult).filter(AnalysisResult.id == analysis_id).first()
        if not rec:
            return

        # # 第一步：转换 pcap -> dat
        # rec.status = "converting"
        # db.commit()
        # dat_path = convert_pcap_to_dat(file_path, UPLOAD_DIR)
        #
        # truth_csv = generate_truth_csv(dat_path, "uploads/truth")
        #
        # # # 第二步：暂时用模拟结果（后面替换成真正的流量分析）
        # # rec.status = "completed"
        # # rec.result_json = json.dumps({"dat_path": dat_path, "converted": True})
        # # rec.updated_at = datetime.now()
        # # db.commit()
        #
        # result = {
        #     "dat_path": dat_path,
        #     "truth_csv": truth_csv,
        #     "status": "truth_generated",
        #     "message": "真值已生成，待接入流量模式挖掘引擎"
        # }
        # rec.result_json = json.dumps(result)
        # rec.status = "completed"
        # rec.updated_at = datetime.now()
        # db.commit()
        # print(f"[成功] 真值生成完成: {truth_csv}")

        rec.status = "converting"
        db.commit()
        dat_path = convert_pcap_to_dat(file_path, UPLOAD_DIR)

        rec.status = "generating_truth"
        db.commit()
        truth_csv = generate_truth_csv(dat_path, "uploads/truth")

        rec.status = "analyzing"
        db.commit()
        analysis_result = analyze_dat(dat_path)

        rec.status = "evaluating"
        db.commit()
        detection_flows = analysis_result.get("overspeed_flows", [])
        eval_metrics = evaluate_detection(truth_csv, detection_flows)

        final_result = {
            "dat_path": dat_path,
            "truth_csv": truth_csv,
            "total_packets": analysis_result.get("total_packets", 0),
            "detected_count": len(detection_flows),
            "overspeed_flows": detection_flows,
            "evaluation": eval_metrics
        }

        rec.result_json = json.dumps(final_result)
        rec.status = "completed"
        rec.updated_at = datetime.now()
        db.commit()
        print(f"[成功] 分析完成，F1={eval_metrics['f1_score']:.4f}")

    except Exception as e:
        print("错误:", e)
        rec = db.query(AnalysisResult).filter(AnalysisResult.id == analysis_id).first()
        if rec:
            rec.status = "failed"
            rec.result_json = json.dumps({"error": str(e)})
            db.commit()
    finally:
        db.close()


@router.post("/upload")
async def upload_file(
    background_tasks: BackgroundTasks,
    file: UploadFile = File(...),
    current_user: User = Depends(get_current_user),
    db: Session = Depends(get_db),
    request: Request = None
):
    # 文件格式校验（简单判断后缀）
    if not file.filename.lower().endswith(".pcap"):
        raise HTTPException(status_code=400, detail="仅支持上传 .pcap 文件")

    ip = request.client.host if request else "unknown"

    # 生成唯一标识
    analysis_id = str(uuid.uuid4())
    file_path = os.path.join(UPLOAD_DIR, f"{analysis_id}_{file.filename}")

    # 保存文件
    content = await file.read()
    with open(file_path, "wb") as f:
        f.write(content)

    # 创建数据库记录
    analysis_record = AnalysisResult(
        user_id=current_user.id,
        file_name=file.filename,
        file_path=file_path,
        status="pending",
        ip_address=ip
    )
    db.add(analysis_record)
    db.commit()
    db.refresh(analysis_record)

    # 启动后台分析任务（不阻塞响应）
    background_tasks.add_task(process_analysis, analysis_record.id, file_path)

    return {
        "message": "文件上传成功，正在分析",
        "analysis_id": analysis_id,
        "file_name": file.filename,
        "status": "pending"
    }


@router.get("/results", response_model=list[AnalysisResponse])
def get_user_results(
    current_user: User = Depends(get_current_user),
    db: Session = Depends(get_db)
):
    """获取当前用户的所有分析历史"""
    results = db.query(AnalysisResult).filter(
        AnalysisResult.user_id == current_user.id
    ).order_by(AnalysisResult.created_at.desc()).all()
    return results


@router.get("/results/{analysis_id}", response_model=AnalysisDetail)
def get_result_detail(
    analysis_id: str,
    current_user: User = Depends(get_current_user),
    db: Session = Depends(get_db)
):
    """获取单次分析详情"""
    # 这里的 analysis_id 是数据库主键 ID，不是上传时返回的 uuid。
    # 为方便，我们用数据库记录 id 作为查询参数。
    # 如果希望用 uuid，需要再存一个 uuid 字段。
    result = db.query(AnalysisResult).filter(
        AnalysisResult.id == int(analysis_id),
        AnalysisResult.user_id == current_user.id
    ).first()
    if not result:
        raise HTTPException(status_code=404, detail="分析记录不存在")
    return result