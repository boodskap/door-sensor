"""Door sensor board for the indoor case. x and y are the case's own (as in case.part.txt)."""
from boardkit import Board, run
b = Board("door_sensor", "Door sensor board",
          outline=[(-19.4, 41.5), (32.2, 41.5), (32.2, 63.5), (-19.4, 63.5)],
          radius=0.3, holes=[(-16.4, 44.4, 2.2), (-16.4, 60.4, 2.2), (23.0, 47.5, 2.2)],
          notes=["Pins as in door_sensor.ino: D7 door contact, closed to GND while the door is shut. D0 and D6 are free."])
b.core(xiao=(4.4, 52.6), wio=(23.0, 52.6), rot=0, d0=None, d6=None, d7="DOOR")
b.battery(plug=(-11.2, 46.6), fet=(19.6, 59.6), res=(24.4, 59.6))
b.radio_caps(c10u=(19.6, 55.8), c100n=(24.4, 55.8))
B = "Door contact"
b.jst("J2", "XH", 2, "DOOR", {1: "DOOR_IN", 2: "GND"}, (-10.8, 57.2), 0, None, B)
b.res("R2", "1k", {1: "DOOR", 2: "DOOR_IN"}, (-16.6, 52.4), 90, block=B)
run(b)
