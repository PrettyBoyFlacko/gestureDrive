# Tutorial
This tutorial assumes a car has already been built.

1. Turn the car ON.
2. Connect to the GestureDrive Wi-Fi.
3. Enter the password GestureDrive1.
4. Open a terminal, cmd, or run Python directly.
5. Go into the pc folder.
6. If you are using Python 3.14+, activate virtual environment in .venv.
7. Run `python gesture_control.py --udp --port 8888`.
8. Put your hands down.

## Controls
The window on your screen will show a live stream of your camera along with a 3x3 grid.

| | | |
| :---: | :---: | :---:|
| Forward Right | Forward | Forward Left|
| Right | Center | Left |
| Reverse Right | Reverse | Reverse Left|

Quick Controlling Tutorial:
1. Raise your right hand and point to the **Center**
2. Raise your left hand up in front of the camera.
3. Pinch your left hand's pointer finger and thumb. This turns gestures **on**.
4. Move your right pointer to **Forward** to drive the car forward.
5. Move your right pointer to **Forward Right** to drive the car backwards.
6. Move your right pointer to **Reverse** to drive the car backwards.
7. Unpinch your left hand's fingers to stop the car at any time.

**For safety, make sure your hands are not within the camera view when you are not controlling it.