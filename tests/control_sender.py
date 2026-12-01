from __future__ import annotations

import cv2
import argparse
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from transport import HeartbeatSender, NullSink, SerialSink, UdpSink  # noqa: E402

from protocol import ( 
    DEFAULT_ESP32_IP,
    DEFAULT_UDP_PORT
)


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="GestureDrive laptop vision + command sender")
    parser.add_argument("--camera", type=int, default=0)
    parser.add_argument("--udp", nargs="?", const=DEFAULT_ESP32_IP, default=None,
                        help="Send commands over WiFi UDP (default host 192.168.4.1)")
    parser.add_argument("--port", type=int, default=DEFAULT_UDP_PORT)
    parser.add_argument("--serial", metavar="COM", help="Send commands over USB serial instead of UDP")
    parser.add_argument("--no-mirror", action="store_true")
    return parser.parse_args()

def translate_angle(steering_norm) -> int:
    SERVO_MIN = 45
    SERVO_CENTER = 90
    SERVO_MAX = 135

    return int(SERVO_CENTER + steering_norm * (SERVO_MAX - SERVO_CENTER))

def main(control_func) -> None:
    args = parse_args()
    mirror = not args.no_mirror

    if args.serial:
        sink = SerialSink(args.serial)
        transport_name = f"serial {args.serial}"
    elif args.udp is not None:
        sink = UdpSink(args.udp, args.port)
        transport_name = f"udp {args.udp}:{args.port}"
    else:
        sink = NullSink()
        transport_name = "print-only"

    sender = HeartbeatSender(sink)
    print(transport_name)

    while True:
        key = cv2.waitKey(1) & 0xFF
        if key == ord('q'):
            return None
            sender.close()
        inputs = control_func()
        command = "DRIVE " + str(255 * inputs[0]) + " " + str(translate_angle(inputs[1]))
        print(command)
        sender.update(command)
    sender.close()

import controllers.hands as hands
import controllers.one_hand as one_hand
import controllers.minimal_hand as min_hand

if __name__ == "__main__":
    main(min_hand.get_commands)