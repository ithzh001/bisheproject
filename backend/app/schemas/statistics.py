from pydantic import BaseModel

class Statistics(BaseModel):
    total_users: int
    total_analyses: int
    total_attacks: int
    # 可以添加更多，比如近7天每日统计等