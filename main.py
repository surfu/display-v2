<<<<<<< HEAD
import cv2, mediapipe as mp

cap = cv2.VideoCapture(0)
=======
import time
import cv2
import serial

PORT = 'COM3'
ser = serial.Serial(PORT, 9600, timeout=0.1)
time.sleep(2)

cap = cv2.VideoCapture(0)
prev_gray = None
last_val = None
last_send = 0.0

try:
  while True:
    ret, frame = cap.read()
    if not ret:
      break

    frame = cv2.flip(frame, 1)
    gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
    gray = cv2.GaussianBlur(gray, (21, 21), 0)

    if prev_gray is None:
      prev_gray = gray
      continue

    delta = cv2.absdiff(prev_gray, gray)
    prev_gray = gray

    thresh = cv2.threshold(delta, 25, 255, cv2.THRESH_BINARY)[1]
    thresh = cv2.dilate(thresh, None, iterations=2)

    contours, _ = cv2.findContours(
        thresh, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE
    )
    active = 1 if any(cv2.contourArea(c) > 4000 for c in contours) else 0

    now = time.monotonic()
    if active != last_val and (now - last_send) >= 0.1:
      ser.write(f'F:{active}\n'.encode('utf-8'))
      last_val = active
      last_send = now

    cv2.putText(
        frame,
        f'Active: {active}',
        (20, 40),
        cv2.FONT_HERSHEY_SIMPLEX,
        1,
        (0, 255, 0),
        2,
    )
    cv2.imshow('OpenCV + Arduino', frame)

    if cv2.waitKey(1) & 0xFF == ord('q'):
      break
finally:
  cap.release()
  cv2.destroyAllWindows()
  if ser.is_open:
    ser.close()
>>>>>>> a0388d269f23e7704168aab64bafced6af9f3e26
