import cv2
import numpy as np
import serial
import time

# --------------------------------
# CONNECT TO ARDUINO
# --------------------------------
arduino = serial.Serial('COM4', 115200)

time.sleep(2)

# --------------------------------
# OPEN CAMERA
# --------------------------------
cap = cv2.VideoCapture(0)

kick_sent = False

while True:

    ret, frame = cap.read()

    if not ret:
        break

    hsv = cv2.cvtColor(frame, cv2.COLOR_BGR2HSV)

    # --------------------------------
    # RED COLOR RANGE
    # --------------------------------

    # RED HAS TWO HSV RANGES
    lower_red1 = np.array([0, 120, 70])
    upper_red1 = np.array([10, 255, 255])

    lower_red2 = np.array([170, 120, 70])
    upper_red2 = np.array([180, 255, 255])

    # CREATE MASKS
    mask1 = cv2.inRange(hsv, lower_red1, upper_red1)
    mask2 = cv2.inRange(hsv, lower_red2, upper_red2)

    # COMBINE MASKS
    mask = mask1 + mask2

    contours, _ = cv2.findContours(
        mask,
        cv2.RETR_TREE,
        cv2.CHAIN_APPROX_SIMPLE
    )

    detected = False

    for cnt in contours:

        area = cv2.contourArea(cnt)

        if area > 800:

            detected = True

            x, y, w, h = cv2.boundingRect(cnt)

            # BALL CENTER
            cx = x + w // 2
            cy = y + h // 2

            # DRAW RECTANGLE
            cv2.rectangle(
                frame,
                (x, y),
                (x+w, y+h),
                (0,0,255),
                2
            )

            # DRAW CENTER
            cv2.circle(
                frame,
                (cx, cy),
                5,
                (0,255,0),
                -1
            )

            # SHOW COORDINATES
            cv2.putText(
                frame,
                f"X:{cx} Y:{cy}",
                (x, y-10),
                cv2.FONT_HERSHEY_SIMPLEX,
                0.6,
                (0,0,255),
                2
            )

            # --------------------------------
            # SEND COORDINATES
            # --------------------------------
            if not kick_sent:

                data = f"{cx},{cy}\n"

                try:

                    arduino.write(data.encode())

                    print("KICK SENT:", data)

                    kick_sent = True

                except Exception as e:

                    print("Serial Error:", e)

            break

    # RESET IF BALL DISAPPEARS
    if not detected:
        kick_sent = False

    cv2.imshow("Robot Vision", frame)
    cv2.imshow("Mask", mask)

    # ESC TO EXIT
    if cv2.waitKey(1) == 27:
        break

cap.release()
cv2.destroyAllWindows()