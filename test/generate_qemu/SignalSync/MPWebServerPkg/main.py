from fastapi import FastAPI, HTTPException, WebSocket
from pydantic import BaseModel
from typing import List, Dict, Tuple
from fastapi.responses import FileResponse
from fastapi.middleware.cors import CORSMiddleware
from fastapi.staticfiles import StaticFiles
from fastapi.responses import FileResponse
import logging

app = FastAPI()

# WebSocket clients
clients: List[WebSocket] = []

# CORS
app.add_middleware(
    CORSMiddleware,
    allow_origins=["http://localhost:3000"],
    allow_credentials=False,
    allow_methods=["*"],
    allow_headers=["*"],
)

# =========================
# STORAGE (composite key)
# =========================
signals: Dict[Tuple[str, str], "Signal"] = {}

# =========================
# MODELS
# =========================

class Signal(BaseModel):
    spdu: str
    sname: str
    lvalue: float
    updated: bool = False


class SignalUpdate(BaseModel):
    spdu: str
    sname: str
    value: float

class BulkUpdateItem(BaseModel):
    spdu: str
    sname: str
    value: float

class AckItem(BaseModel):
    spdu: str
    sname: str


# =========================
# LOGGING
# =========================

logging.basicConfig(
    level=logging.INFO,
    format="%(asctime)s [%(levelname)s] %(message)s",
    handlers=[
        logging.FileHandler("app.log"),
        logging.StreamHandler()
    ]
)

logger = logging.getLogger(__name__)

# =========================
# APIs
# =========================

app.mount("/static", StaticFiles(directory="frontend/build/static"), name="static")

@app.get("/")
def serve_ui():
    return FileResponse("frontend/build/index.html")

# POST from C++
@app.post("/signals/bulk")
async def receive_signals(data: List[Signal]):
    logger.info("=== RECEIVED DATA ===")

    for s in data:
        key = (s.spdu, s.sname)
        logger.info(f"spdu={s.spdu}, sname={s.sname}, value={s.lvalue}")
        signals[key] = s

    await notify_clients()
    return {"status": "ok"}


# GET for UI
@app.get("/signals")
def get_signals():
    return list(signals.values())


# Optional HTML serving
@app.get("/")
def serve_ui():
    return FileResponse("index.html")


# GET changed signals (for C++)
@app.get("/signals/changed")
def get_changed_signals():
    changed = [s for s in signals.values() if s.updated]
    if changed:
        logger.info(f"Changed signals: {changed}")
    return changed


# PUT update from UI
@app.put("/signals")
async def update_signal(data: SignalUpdate):
    key = (data.spdu, data.sname)

    logger.info(f"PUT HIT → spdu={data.spdu}, sname={data.sname}, value={data.value}")

    if key not in signals:
        raise HTTPException(status_code=404, detail="Signal not found")

    signals[key].lvalue = data.value
    signals[key].updated = True

    await notify_clients()
    return {"status": "updated"}


# ACK from C++
@app.post("/signals/ack")
async def acknowledge(data: List[AckItem]):
    for item in data:
        key = (item.spdu, item.sname)
        if key in signals:
            signals[key].updated = False

    await notify_clients()
    return {"status": "acknowledged"}


# =========================
# WebSocket
# =========================

@app.websocket("/ws")
async def websocket_endpoint(websocket: WebSocket):
    await websocket.accept()
    clients.append(websocket)

    logger.info(f"Client connected. Total: {len(clients)}")

    try:
        while True:
            await websocket.receive_text()
    except:
        clients.remove(websocket)
        logger.info(f"Client disconnected. Total: {len(clients)}")


@app.put("/signals/bulk")
async def bulk_update_signals(data: List[BulkUpdateItem]):
    updated_count = 0

    for item in data:
        key = (item.spdu, item.sname)

        if key in signals:
            signals[key].lvalue = item.value
            signals[key].updated = True
            updated_count += 1

    logger.info(f"Bulk update count: {updated_count}")

    await notify_clients()
    return {"status": "bulk updated", "count": updated_count}
    
# =========================
# Helper
# =========================

async def notify_clients():
    disconnected = []

    for client in clients:
        try:
            await client.send_json({"type": "signals_updated"})
        except:
            disconnected.append(client)

    for d in disconnected:
        clients.remove(d)