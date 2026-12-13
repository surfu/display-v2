import cv2, mediapipe as mp
base, vis = mp.tasks.BaseOptions, mp.tasks.vision
opt = vis.HandLandmarkerOptions(
    base('hand_landmarker.task'),
    vis.RunningMode.VIDEO,
    1
)
fps = 0
cap  = cv2.VideoCapture(0)
with vis.HandLandmarker.create_from_options(opt) as det:
    while True:
        run, img = cap.read()
        img = cv2.flip(img ,1)
        fps +=30
        mp_img = mp.Image(mp.ImageFormat.SRGB,cv2.cvtColor(img, cv2.COLOR_BGR2RGB))
        res = det.detect_for_video(mp_img,fps)
        h,w = img.shape[:2]
        if res.hand_landmarks:
            for hand in res.hand_landmarks:
                dist =(((hand[4].x-hand[8].x)**2+(hand[4].y-hand[8].y)**2)**0.5)*100
                res = round(1 + (dist-2)*99/(35-2),2)
                p1 = (int(hand[4].x * w), int(hand[4].y * h))
                p2 = (int(hand[8].x * w), int(hand[8].y * h))
                cv2.line(img, p1, p2, (225, 225, 225), 2)
                cv2.putText(img,str(res),(200,40),cv2.FONT_HERSHEY_SIMPLEX,1,(255,255,255),3)
        cv2.imshow("name", img)
        if cv2.waitKey(1) & 0xff == ord('q'):
            break