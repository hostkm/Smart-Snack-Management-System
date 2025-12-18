from flask import Flask, request, jsonify
import requests

app = Flask(__name__)
DJANGO_URL = "http://127.0.0.1:8000/check_user"

@app.route("/process", methods=["POST"])
def process():
    try:
        data = request.get_json()
        print("\n--- ESP32 Payload ---")
        print(data)

        response = requests.post(DJANGO_URL, json=data)
        print("Django Response:", response.text)

        return jsonify(response.json()), 200
    except Exception as e:
        return jsonify({"error": str(e)}), 500

app.run(host="0.0.0.0", port=5000, debug=True)
