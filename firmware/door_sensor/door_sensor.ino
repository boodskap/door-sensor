// Door and window sensor: Seeed XIAO nRF52840 + Wio-SX1262 + a magnetic door contact. It tells the
// home receiver or a LoRaWAN gateway at once when the door opens or shuts, and when it was left
// open. Watching the contact is in contact_watch.h. Sleeping, radio, LoRaWAN and settings are in
// sensor_node.h, which every sensor product shares.
#include "sensor_node.h"

#include "contact_watch.h"

ContactWatch door(D7);

void look() { door.look(setting(sensorlink::kDoorDelayMin) * 60000UL); }

void prepareSensor() {}

// sensor_node.h asks this every SLEEP_STEP_MS while the sensor sleeps.
bool reportNow() {
  look();
  return door.news() && readBatteryMv() >= BATTERY_STOP_MV;
}

void measure(sensorlink::Report& report, float) {
  look();
  door.sending();
  report.values.add(sensorlink::kOpen, door.isOpen());
  report.values.add(sensorlink::kLeftOpen, door.leftOpen());
  report.values.add(sensorlink::kCount, door.opens());
}

void reported(bool delivered) { door.sent(delivered); }

void setup() { beginNode(); }
void loop() { runNode(); }
