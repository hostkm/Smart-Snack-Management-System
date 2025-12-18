from django.db import models

class User(models.Model):
    nfc_id = models.CharField(max_length=10, unique=True)
    recommended_item = models.CharField(max_length=5)

    def __str__(self):
        return f"{self.nfc_id} - {self.recommended_item}"