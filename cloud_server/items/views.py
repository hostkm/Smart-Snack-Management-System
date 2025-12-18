from django.http import JsonResponse
from django.shortcuts import render
from django.views.decorators.csrf import csrf_exempt
from .models import User
import json

# Global variables stored in memory
LATEST_TEMP = 0
LATEST_WARNING = "NORMAL"

# Static machine data
TREND_ITEMS = ["Chips", "Cookies"]
VALID_USERS = ["X", "Y", "Z"]

# Mapping recommendations for X, Y, Z
USER_RECOMMEND = {
    "X": "Premium Chips",
    "Y": "Chocolate Cookies",
    "Z": "Orange Juice"
}

@csrf_exempt
def check_user(request):
    global LATEST_TEMP, LATEST_WARNING

    # Load JSON from ESP32 → Flask
    data = json.loads(request.body)

    mode = data.get("mode")
    nfcID = data.get("id")
    temperature = data.get("temperature")
    warning = data.get("warning")

    # Store latest environmental data
    LATEST_TEMP = temperature
    LATEST_WARNING = warning

    # --------- Guest Mode ---------
    if mode == 2:
        return JsonResponse({
            "trend": TREND_ITEMS,
            "recommended": []
        })

    # --------- User Mode ---------
    if nfcID in VALID_USERS:
        recommended = [USER_RECOMMEND[nfcID]]
        return JsonResponse({
            "trend": TREND_ITEMS,
            "recommended": recommended
        })

    # --------- Invalid User ---------
    return JsonResponse({
        "trend": TREND_ITEMS,
        "recommended": [],
        "message": "User not found"
    })


# ================================
# DASHBOARD HTML PAGE
# ================================
def dashboard(request):
    context = {
        "users": USER_RECOMMEND,
        "trend": TREND_ITEMS,
        "temperature": LATEST_TEMP,
        "warning": LATEST_WARNING
    }

    return render(request, "items/dashboard.html", context)
