import hashlib, json, subprocess, datetime
def hash_evento(evento: dict) -> bytes:
payload = json.dumps(evento, sort_keys=True).encode()
return hashlib.sha256(payload).digest()
def construir_arbol_merkle(hashes: list[bytes]) -> bytes:
nivel = hashes[:]
if not nivel:
return hashlib.sha256(b"").digest()
while len(nivel) > 1:
siguiente = []
for i in range(0, len(nivel), 2):
izq = nivel[i]
der = nivel[i + 1] if i + 1 < len(nivel) else izq
siguiente.append(hashlib.sha256(izq + der).digest())
nivel = siguiente
return nivel[0] # raiz de Merkle
def anclar_dia(eventos_del_dia: list[dict]):
eventos_ordenados = sorted(eventos_del_dia, key=lambda e: e["timestamp"])
hashes = [hash_evento(e) for e in eventos_ordenados]
raiz = construir_arbol_merkle(hashes)
fecha = datetime.date.today().isoformat()
with open(f"merkle_root_{fecha}.bin", "wb") as f:
f.write(raiz)
# OpenTimestamps CLI: ancla el archivo con la raiz en Bitcoin (agregado, sin gas)
subprocess.run(["ots", "stamp", f"merkle_root_{fecha}.bin"], check=True)
return raiz.hex()