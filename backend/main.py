from fastapi import FastAPI
from app.core.config import settings
from app.db.base import Base
from app.db.session import engine, get_db, SessionLocal
from sqlalchemy import text
from app.api.v1 import api_router
from app.models import user, analysis
from app.models.user import User
from app.core.security import get_password_hash
from app.services.cpp_tools import compile_overflowtruth, compile_flow_analyzer

import os


# 创建所有表（目前还没有模型表，但会连接数据库）
Base.metadata.create_all(bind=engine)


app = FastAPI(title = "基于无窗口数据流模式的网络超速流量检测系统设计与实现", version = "1.0.0")

app.include_router(api_router, prefix="/api/v1")


@app.get("/")
def root():
    return {"message": "系统运行中，请访问 /docs 查看接口文档"}


# 添加一个测试端点，用来验证数据库连接
@app.get("/test-db")
def test_db():
    try:
        db = next(get_db())
        db.execute(text("SELECT 1"))
        return {"status": "success", "message": "MySQL 数据库连接正常"}
    except Exception as e:
        return {"status": "error", "message": str(e)}



@app.on_event("startup")
def init_admin():
    admin_username = os.getenv("ADMIN_USERNAME", "admin")
    admin_password = os.getenv("ADMIN_PASSWORD", "password")
    db = SessionLocal()
    try:
        existing_admin = db.query(User).filter(User.role == "admin").first()
        if not existing_admin:
            admin = User(
                username=admin_username,
                hashed_password=get_password_hash(admin_password),
                role="admin"
            )
            db.add(admin)
            db.commit()
            print(f"[Init] 管理员账号已创建: {admin_username}")
        else:
            print(f"[Init] 管理员账号已存在")
    except Exception as e:
        print(f"[Init] 创建管理员失败: {e}")
    finally:
        db.close()


    if not os.path.exists("./overflowtruth"):
        print("[Init] overflowtruth 不存在，开始编译...")
        try:
            compile_overflowtruth()
            print("[Init] overflowtruth 编译完成")
        except Exception as e:
            print(f"[Init] overflowtruth 编译失败: {e}")

    if not os.path.exists("./flow_analyzer"):
        print("[Init] flow_analyzer 不存在，开始编译...")
        try:
            compile_flow_analyzer()
            print("[Init] flow_analyzer 编译完成")
        except Exception as e:
            print(f"[Init] flow_analyzer 编译失败: {e}")

    else:
        print("[Init] overflowtruth 已存在，跳过编译")
