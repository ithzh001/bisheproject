from pydantic import BaseModel
from typing import Optional
from datetime import datetime

class AnalysisResponse(BaseModel):
    id: int
    file_name: str
    status: str
    result_json: Optional[str] = None
    created_at: datetime
    updated_at: Optional[datetime] = None

    class Config:
        from_attributes = True

class AnalysisDetail(AnalysisResponse):
    user_id: int
    file_path: str

class AnalysisLog(BaseModel):
    id: int
    file_name: str
    status: str
    ip_address: Optional[str] = None
    username: Optional[str] = None
    created_at: datetime
    updated_at: Optional[datetime] = None

    class Config:
        from_attributes = True