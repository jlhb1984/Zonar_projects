from fastapi import FastAPI
from pydantic import BaseModel

app = FastAPI()

class DecodeRequest(BaseModel):
    raw_data: str

@app.post("/decode")
def decode(request: DecodeRequest):

    msb=request.raw_data[10:12]
    lsb=request.raw_data[8:10]
    measure=msb+lsb
    dec_measure=int(measure,16)
    a=request.raw_data[8:12]
    result={"N code: ":dec_measure,"Prefix":request.raw_data[0:2],"Sender network address":request.raw_data[2:4],"Command code":request.raw_data[4:6],"Temperature":request.raw_data[6:8],"User value of fuel level":request.raw_data[8:12],"Technological value of fuel level":request.raw_data[12:16],"CRC":request.raw_data[16:18]}

    return {
        "decoded_data": result
    }