import configparser
import logging
import os

from fastapi import FastAPI, HTTPException, WebSocket
from fastapi.middleware.cors import CORSMiddleware
from fastapi.responses import FileResponse
from fastapi.staticfiles import StaticFiles
from pydantic import BaseModel
from typing import Dict, List, Tuple

_SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))

def _load_config(path: str) -> configparser.ConfigParser:
    cfg = configparser.ConfigParser()
    cfg.read(path)
    return cfg

_cfg = _load_config(os.path.join(_SCRIPT_DIR, "config.ini"))

def _get(section: str, key: str, fallback: str) -> str:
    return _cfg.get(section, key, fallback=fallback)

BACKEND_HOST        = _get("server",   "host",           "0.0.0.0")
BACKEND_PORT        = int(_get("server", "port",          "8000"))
CORS_ORIGIN         = _get("cors",     "allowed_origin", "http://localhost:3000")
LOG_LEVEL           = _get("logging",  "level",          "info").upper()
LOG_FILE            = _get("logging",  "file",           "logs/app.log")

LOG_FILE_ABS = LOG_FILE if os.path.isabs(LOG_FILE) else os.path.join(_SCRIPT_DIR, LOG_FILE)
os.makedirs(os.path.dirname(LOG_FILE_ABS), exist_ok=True)

logging.basicConfig(
    level=getattr(logging, LOG_LEVEL, logging.INFO),
    format="%(asctime)s [%(levelname)s] %(message)s",
    handlers=[
        logging.FileHandler(LOG_FILE_ABS),
        logging.StreamHandler()
    ]
)

logger = logging.getLogger(__name__)
logger.info(f"Config loaded — host={BACKEND_HOST} port={BACKEND_PORT} cors={CORS_ORIGIN} log={LOG_FILE_ABS} level={LOG_LEVEL}")

app = FastAPI()

_BUILD_DIR = os.path.join(_SCRIPT_DIR, "frontend", "build")
if os.path.isdir(os.path.join(_BUILD_DIR, "static")):
    app.mount("/static", StaticFiles(directory=os.path.join(_BUILD_DIR, "static")), name="static")

clients: List[WebSocket] = []

app.add_middleware(
    CORSMiddleware,
    allow_origins=[CORS_ORIGIN],
    allow_credentials=False,
    allow_methods=["*"],
    allow_headers=["*"],
)

signals: Dict[Tuple[str, str], "Signal"] = {}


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


@app.post("/signals/bulk")
async def receive_signals(data: List[Signal]):
    logger.info("=== RECEIVED DATA ===")
    for s in data:
        key = (s.spdu, s.sname)
        logger.info(f"spdu={s.spdu}, sname={s.sname}, value={s.lvalue}")
        signals[key] = s
    await notify_clients()
    return {"status": "ok"}


@app.get("/signals")
def get_signals():
    return list(signals.values())


@app.get("/")
def serve_ui():
    build_index = os.path.join(_BUILD_DIR, "index.html")
    if os.path.isfile(build_index):
        return FileResponse(build_index)
    return FileResponse("index.html")


@app.get("/{filename}")
def serve_static_root(filename: str):
    build_file = os.path.join(_BUILD_DIR, filename)
    if os.path.isfile(build_file):
        return FileResponse(build_file)
    raise HTTPException(status_code=404, detail="Not found")


@app.get("/signals/changed")
def get_changed_signals():
    changed = [s for s in signals.values() if s.updated]
    if changed:
        logger.info(f"Changed signals: {changed}")
    return changed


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


@app.post("/signals/ack")
async def acknowledge(data: List[AckItem]):
    for item in data:
        key = (item.spdu, item.sname)
        if key in signals:
            signals[key].updated = False
    await notify_clients()
    return {"status": "acknowledged"}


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


async def notify_clients():
    disconnected = []
    for client in clients:
        try:
            await client.send_json({"type": "signals_updated"})
        except:
            disconnected.append(client)
    for d in disconnected:
        clients.remove(d)
