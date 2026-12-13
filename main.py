import time, cv2, mediapipe as mp, serial

PORT = 'COM3'
ser = serial.Serial(PORT, 9600, timeout=0.1)
time.sleep(2)

base, vis = mp.tasks.BaseOptions, mp.tasks.vision
opt = vis.HandLandmarkerOptions(
    base('hand_landmarker.task'), vis.RunningMode.VIDEO, 1
)
fps = 0
last_val = None
last_send = 0.0

cap = cv2.VideoCapture(0)
try:
  with vis.HandLandmarker.create_from_options(opt) as det:
    while True:
      run, img = cap.read()
      if not run:
        break
      img = cv2.flip(img, 1)
      fps += 30
      mp_img = mp.Image(
          mp.ImageFormat.SRGB, cv2.cvtColor(img, cv2.COLOR_BGR2RGB)
      )
      mp_res = det.detect_for_video(mp_img, fps)
      h, w = img.shape[:2]

      if mp_res.hand_landmarks:
        for hand in mp_res.hand_landmarks:
            dist = (
                ((hand[4].x - hand[8].x) ** 2 + (hand[4].y - hand[8].y) ** 2)
                ** 0.5
            ) * 100
            val = round(1 + (dist - 2) * 99 / (35 - 2), 2)
            val = max(1.0, min(100.0, val))

            p1 = (int(hand[4].x * w), int(hand[4].y * h))
            p2 = (int(hand[8].x * w), int(hand[8].y * h))
            cv2.line(img, p1, p2, (225, 225, 225), 2)
            cv2.putText(
                img,
                str(val),
                (200, 40),
                cv2.FONT_HERSHEY_SIMPLEX,
                1,
                (255, 255, 255),
                3,
            )

        now = time.monotonic()
        if val != last_val and (now - last_send) >= 0.1:
            ser.write(f'{val}\n'.encode('utf-8'))
            last_val = val
            last_send = now

      cv2.imshow('name', img)
      if cv2.waitKey(1) & 0xFF == ord('q'):
        break
finally:
    cap.release()
    cv2.destroyAllWindows()
    if ser.is_open:
        ser.close()