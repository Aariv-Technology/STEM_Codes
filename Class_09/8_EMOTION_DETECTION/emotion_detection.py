import cv2
from deepface import DeepFace

# Load OpenCV Haar Cascade face detector
face_cascade = cv2.CascadeClassifier(
    cv2.data.haarcascades + "haarcascade_frontalface_default.xml"
)

if face_cascade.empty():
    raise RuntimeError("Failed to load Haar cascade classifier.")

# Open default webcam
cap = cv2.VideoCapture(0)
if not cap.isOpened():
    raise RuntimeError("Could not open webcam (VideoCapture index 0).")

try:
    while True:
        ret, frame = cap.read()
        if not ret:
            print("Failed to grab frame from webcam.")
            break

        # Convert frame to grayscale for face detection
        gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)

        # Detect faces
        faces = face_cascade.detectMultiScale(
            gray,
            scaleFactor=1.1,
            minNeighbors=5,
            minSize=(40, 40),
        )

        # Analyze each detected face
        for (x, y, w, h) in faces:
            cv2.rectangle(frame, (x, y), (x + w, y + h), (0, 255, 0), 2)

            face = frame[y : y + h, x : x + w]
            if face.size == 0:
                continue

            try:
                result = DeepFace.analyze(
                    face,
                    actions=["emotion"],
                    enforce_detection=False,
                    detector_backend="opencv",
                )

                # DeepFace returns a list of dicts (or a single dict in older versions)
                analysis = result[0] if isinstance(result, list) else result
                emotion = analysis["dominant_emotion"]

                cv2.putText(
                    frame,
                    emotion,
                    (x, max(y - 10, 20)),
                    cv2.FONT_HERSHEY_SIMPLEX,
                    0.9,
                    (0, 255, 0),
                    2,
                )
            except Exception as err:
                print("Analysis error:", err)

        cv2.imshow("Face Emotion Detection", frame)

        # Press 'q' or ESC to quit
        key = cv2.waitKey(1) & 0xFF
        if key in (ord("q"), 27):
            break
finally:
    cap.release()
    cv2.destroyAllWindows()

