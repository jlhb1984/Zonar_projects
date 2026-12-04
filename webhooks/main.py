from fastapi import FastAPI
from pydantic import BaseModel

app = FastAPI()

class DeviceEvent(BaseModel):
    deviceId: str
    status: str

@app.post("/webhook")
async def webhook(event: DeviceEvent):
    print(event)

    return {"status": "success"}