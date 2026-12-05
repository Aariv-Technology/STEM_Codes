# Real-Time Face Emotion Detection (`emotion_detection.py`)

## Overview
Detects faces in real time from a computer webcam using **OpenCV Haar Cascades** and classifies facial emotions (`happy`, `sad`, `angry`, `surprise`, `fear`, `disgust`, `neutral`) using **DeepFace**, overlaying bounding boxes and emotion labels on the live video feed.

## Requirements
- Python 3.9 – 3.12 (recommended for TensorFlow / DeepFace compatibility)
- Working Webcam (`VideoCapture(0)`)
- Internet connection on first run (to download DeepFace emotion model weights)

## Installation & Running
```bash
python3 -m venv .venv
source .venv/bin/activate      # Windows: .venv\Scripts\activate
pip install -r requirements.txt
python emotion_detection.py
```
Press **`q`** or **`ESC`** in the video window to exit cleanly.

## How It Works
1. Captures frames from the default webcam (`cv2.VideoCapture(0)`).
2. Converts each frame to grayscale and detects face bounding boxes using `haarcascade_frontalface_default.xml`.
3. Crops each detected face region and passes it to `DeepFace.analyze(..., actions=["emotion"], enforce_detection=False)`.
4. Draws a green bounding box and the predicted `dominant_emotion` above each face.

## Troubleshooting
- **Slow FPS:** DeepFace runs neural inference on every frame per face; good lighting and single-face framing improve speed, or you can analyze every *N*-th frame.
- **Webcam permission error (macOS):** Grant Camera access to your Terminal / IDE under *System Settings → Privacy & Security → Camera*.

