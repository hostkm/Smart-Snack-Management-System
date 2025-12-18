from django.contrib import admin
from django.urls import path
from items.views import check_user, dashboard

urlpatterns = [
    path('admin/', admin.site.urls),
    path('check_user', check_user),
    path('dashboard', dashboard),
]
