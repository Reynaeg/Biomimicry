import cv2
import numpy as np
import requests
from ultralytics import YOLO

PI = "http://10.200.234.2:8000" # pi's ip address (shown after running 'python3 raspberrypi.py')
zone = (270, 190, 370, 290) # area underneath the pollination tip (x1, y1 (top left), x2, y2 (bottom right)) (still needs to be changed)
model = YOLO("best.pt") # strawberry flower detection model         
zone_was_empty = True # remembers whether any detected flower was in the zone in the last image (prevents sending multiple signals to the pi for the same flower)
confidence = 0.5 # model's certainty of it being a flower for it to count (0 - 1)

while True:
    # asks the pi for an image
    data = requests.get(PI + "/capture", timeout=5).content
    frame = cv2.imdecode(np.frombuffer(data, np.uint8), cv2.IMREAD_COLOR)
    # runs the model on the image
    result = model(frame, conf=confidence, verbose=False)[0]
    # checks whether the center of any detected flower is in the zone
    in_zone = any(zone[0] < x < zone[2] and zone[1] < y < zone[3] for x, y, w, h in result.boxes.xywh)

    # shows the result images of the model with the zone
    view = result.plot()
    cv2.rectangle(view, zone[:2], zone[2:], (0, 255, 0) if in_zone else (0, 0, 255), 2)
    cv2.imshow("BarBee", view)
    cv2.waitKey(1)
    
    # sends the signal to the pi
    if in_zone and zone_was_empty:
        print("GO")
        print(requests.get(PI + "/go", timeout=70).text)
        zone_was_empty = False
        
    # can only send a signal to the pi again if no detected flower was in the zone in the last image
    if not in_zone:
        zone_was_empty = True
