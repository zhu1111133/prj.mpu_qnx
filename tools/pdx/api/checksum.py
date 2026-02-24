
import hashlib

digestSize = 256 * 2

def sha256(path, chunk_size=1024 * 1024):  # 1MB/chunk
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(chunk_size), b""):
            h.update(chunk)

    hexdigest = h.hexdigest()
    # if size of hexdigest is less than 256 bytes, pad with leading zeros afterwards
    if len(hexdigest) < digestSize:
        hexdigest = hexdigest.ljust(digestSize, '0')
    return hexdigest

def sha1(path, chunk_size=1024 * 1024):
    h = hashlib.sha1()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(chunk_size), b""):
            h.update(chunk)
            
    hexdigest = h.hexdigest()
    # if size of hexdigest is less than 256 bytes, pad with leading zeros afterwards
    if len(hexdigest) < digestSize:
        hexdigest = hexdigest.ljust(digestSize, '0')
    return hexdigest
