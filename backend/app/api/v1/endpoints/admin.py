from fastapi import APIRouter, Depends, BackgroundTasks, HTTPException
from sqlalchemy.orm import Session
from app.api.v1.deps import get_current_admin, get_db
from app.models.user import User
from app.models.analysis import AnalysisResult
from app.schemas.user import UserResponse
from app.schemas.analysis import AnalysisLog
from app.schemas.statistics import Statistics
from typing import List

from app.services.cpp_tools import compile_all
import logging

from app.models.user import User
import json

from datetime import datetime, timedelta

router = APIRouter()

@router.get("/users", response_model=List[UserResponse])
def get_all_users(
    db: Session = Depends(get_db),
    admin: User = Depends(get_current_admin)
):
    # 返回所有普通用户（也可返回所有，但通常只看普通用户）
    users = db.query(User).filter(User.role == "user").order_by(User.created_at.desc()).all()
    return users

@router.get("/logs", response_model=List[AnalysisLog])
def get_all_logs(
    db: Session = Depends(get_db),
    admin: User = Depends(get_current_admin)
):
    results = db.query(AnalysisResult).order_by(AnalysisResult.created_at.desc()).all()
    logs = []
    for r in results:
        logs.append({
            "id": r.id,
            "file_name": r.file_name,
            "status": r.status,
            "ip_address": r.ip_address,
            "username": r.user.username if r.user else "unknown",
            "created_at": r.created_at,
            "updated_at": r.updated_at
        })
    return logs

@router.get("/statistics", response_model=Statistics)
# def get_statistics(
#     db: Session = Depends(get_db),
#     admin: User = Depends(get_current_admin)
# ):
#     total_users = db.query(User).filter(User.role == "user").count()
#     total_analyses = db.query(AnalysisResult).count()
#     total_attacks = db.query(AnalysisResult).filter(
#         AnalysisResult.result_json.contains('"is_ddos": true')
#     ).count()
#     return {
#         "total_users": total_users,
#         "total_analyses": total_analyses,
#         "total_attacks": total_attacks
#     }

@router.get("/statistics")
def get_statistics(
    db: Session = Depends(get_db),
    admin: User = Depends(get_current_admin)
):
    total_analyses = db.query(AnalysisResult).count()

    # 统计 result_json 中包含 detected_count > 0 的记录数作为超速流次数
    overspeed_count = 0
    all_results = db.query(AnalysisResult).filter(AnalysisResult.status == "completed").all()
    for r in all_results:
        try:
            data = json.loads(r.result_json or "{}")
            if data.get("detected_count", 0) > 0:
                overspeed_count += 1
        except:
            pass

    normal_count = total_analyses - overspeed_count

    return {
        "total_analyses": total_analyses,
        "overspeed_detected": overspeed_count,
        "normal_count": normal_count
    }


@router.post("/compile")
async def compile_modules(
    background_tasks: BackgroundTasks,
    admin_user = Depends(get_current_admin)
):
    """
    重新编译所有 C++ 算法模块（异步执行）
    """
    async def run_compile():
        try:
            results = compile_all()
            logging.info(f"编译完成: {results}")
        except Exception as e:
            logging.error(f"编译失败: {e}")

    background_tasks.add_task(run_compile)
    return {"message": "编译任务已提交，请稍后检查日志"}


@router.get("/results/{analysis_id}")
def get_result_detail_as_admin(
    analysis_id: int,
    db: Session = Depends(get_db),
    admin: User = Depends(get_current_admin)
):
    result = db.query(AnalysisResult).filter(AnalysisResult.id == analysis_id).first()
    if not result:
        raise HTTPException(status_code=404, detail="分析记录不存在")
    # 为了方便前端展示，附加上用户名
    username = result.user.username if result.user else "unknown"
    return {
        "id": result.id,
        "user_id": result.user_id,
        "username": username,
        "file_name": result.file_name,
        "file_path": result.file_path,
        "status": result.status,
        "result_json": result.result_json,
        "ip_address": result.ip_address,
        "created_at": result.created_at,
        "updated_at": result.updated_at
    }


from sqlalchemy import func


@router.get("/statistics/daily")
def get_daily_statistics(
        db: Session = Depends(get_db),
        admin: User = Depends(get_current_admin)
):
    """
    返回最近 7 天每天的分析次数，用于折线图
    """
    today = datetime.now().date()
    # 生成最近 7 天的日期列表
    dates = [(today - timedelta(days=i)).strftime("%m-%d") for i in range(6, -1, -1)]

    # 用字典存储每天的数量
    daily_counts = {date: 0 for date in dates}

    # 查询最近 7 天的记录（按日期分组统计）
    seven_days_ago = today - timedelta(days=6)
    records = db.query(
        func.date(AnalysisResult.created_at).label("date"),
        func.count(AnalysisResult.id).label("count")
    ).filter(
        func.date(AnalysisResult.created_at) >= seven_days_ago
    ).group_by(
        func.date(AnalysisResult.created_at)
    ).all()

    for r in records:
        date_str = r.date.strftime("%m-%d") if hasattr(r.date, 'strftime') else str(r.date)[-5:]
        if date_str in daily_counts:
            daily_counts[date_str] = r.count

    return {
        "dates": dates,
        "counts": [daily_counts[d] for d in dates]
    }