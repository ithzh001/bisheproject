from fastapi import APIRouter
from app.api.v1.endpoints import auth, analysis, user, admin

api_router = APIRouter()
api_router.include_router(auth.router, prefix="/auth", tags=["认证"])
api_router.include_router(analysis.router, prefix="/analysis", tags=["分析"])
api_router.include_router(user.router, prefix="/user", tags=["用户"])
api_router.include_router(admin.router, prefix="/admin", tags=["管理员"])