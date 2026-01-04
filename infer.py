import torch
import torch.nn as nn
from torchvision import transforms, models

model = models.mobilenet_v2()
model.classifier[1] = nn.Linear(1280, 2)
model.load_state_dict(torch.load("bouncer_model.pth", map_location="cpu"))
model.eval()

img = transform(Image.open("test.jpg")).unsqueeze(0)

with torch.no_grad():
    output = model(img)
    pred = torch.argmax(output, dim=1)

print("Resting" if pred.item() == 0 else "Bouncing")
