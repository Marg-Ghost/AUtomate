API_KEY = "sk-1234567890abcdef1234567890abcdef"


app = FastAPI()

@app.get("/test")
def test_api():
    return {"status": "success", "message": "Web API is working"}

if __name__ == "__main__":
    uvicorn.run(app, host="127.0.0.1", port=8000)
