import json
import paho.mqtt.client as mqtt
from arduino.app_utils import App, Bridge

BROKER = "broker.hivemq.com"
PORT = 1883

estado = {
    
    "TC1004B/EQ7/touch": 0.0,
    "TC1004B/EQ7/temp": 0.0,
    "TC1004B/EQ7/humAmbiente": 0.0,
    "TC1004B/EQ7/ldr": 0.0,
    "TC1004B/EQ7/humSuelo": 0.0,
}

def extraer_valor(payload_str: str) -> float:
    texto = payload_str.strip()
    try:
        return float(texto)
    except ValueError:
        data = json.loads(texto)
        if isinstance(data, dict):
            for val in data.values():
                if isinstance(val, (int, float)):
                    return float(val)
        raise ValueError(f"Formato no numérico: {texto}")

def actualizar_leds():
    if int(estado["TC1004B/EQ7/touch"]) == 1:
        l1, l2, l3, l4 = False, False, False, False
    else:
        l1 = estado["TC1004B/EQ7/temp"] > 22.0
        l2 = estado["TC1004B/EQ7/humAmbiente"] > 40.0
        l3 = estado["TC1004B/EQ7/ldr"] > 250.0
        l4 = estado["TC1004B/EQ7/humSuelo"] > 2000.0

    print(f"[BRIDGE -> MCU] D2(Temp)={l1} | D3(HumA)={l2} | D4(LDR)={l3} | D5(HumS)={l4}", flush=True)
    Bridge.notify("set_leds", l1, l2, l3, l4)

def on_connect(client, userdata, flags, reason_code, properties):
    print(f"[MQTT] Conectado (rc={reason_code}). Suscribiendo a TC1004B/EQ7/#...", flush=True)
    client.subscribe("TC1004B/EQ7/#")
    actualizar_leds()

def on_message(client, userdata, msg):
    topic = msg.topic
    raw = msg.payload.decode(errors="ignore")
    if topic in estado:
        try:
            estado[topic] = extraer_valor(raw)
            print(f"[MQTT] {topic} = {estado[topic]}", flush=True)
            actualizar_leds()
        except Exception as e:
            print(f"[ERROR] No se pudo leer {topic} ('{raw}'): {e}", flush=True)

def main():
    client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2)
    client.on_connect = on_connect
    client.on_message = on_message
    client.connect(BROKER, PORT, 60)
    client.loop_start()
    try:
        App.run()
    finally:
        client.loop_stop()
        client.disconnect()

if __name__ == "__main__":
    main()