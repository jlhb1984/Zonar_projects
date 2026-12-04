import requests

payload = {
    "raw_data": "010203041005200A0F55"
}

response = requests.post(
    "http://127.0.0.1:8000/decode",
    json=payload
)

print(response.json())