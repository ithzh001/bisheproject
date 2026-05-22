from fastapi import APIRouter, Depends
from app.api.v1.deps import get_current_user
from app.models.user import User
from app.schemas.user import UserProfile

router = APIRouter()

@router.get("/me", response_model=UserProfile)
def read_current_user(current_user: User = Depends(get_current_user)):
    """
    返回当前登录用户的个人信息（用户名、注册时间等）
    """
    return current_user