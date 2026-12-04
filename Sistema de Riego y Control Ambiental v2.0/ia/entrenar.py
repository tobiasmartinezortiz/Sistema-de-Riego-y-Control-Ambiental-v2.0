from ultralytics import YOLO
# Parte de pesos preentrenados publicos (COCO) como punto de partida,
# NO se usa directamente como modelo final: solo como base de transfer learning
modelo = YOLO("yolov8n.pt")
# Entrenamiento con dataset propio del huerto (imagenes + etiquetas propias)
resultados = modelo.train(
data="huerta_plagas.yaml", # define train/val con imagenes propias etiquetadas
epochs=80,
imgsz=320,
batch=8,
patience=15,
project="huerta_ia",
name="plagas_v1_propio",
)
# Exportar a TFLite INT8 para correr en Raspberry Pi (edge)
modelo.export(format="tflite", int8=True)