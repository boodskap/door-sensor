// Runs the sketch itself against a pretend door. Runs on a computer: tests/run.sh
#include <cstdio>

#include "door_sensor.ino"

uint32_t fakeMs = 0;
bool fakePullUp = false;
uint16_t fakeBatteryMv = 4000;
int32_t fakeDoorDelayMin = -1;
static bool shut = true;
static int chatter = 0;  // readings that still flip
bool fakeMagnetNear() {
  if (chatter > 0) return chatter-- % 2 ? shut : !shut;
  return shut;
}

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static bool receiverThere = true;
static int early = 0;
static sensorlink::Report last;
static void round() {
  last = sensorlink::Report();
  measure(last, 25);
  delay(400);  // the radio
  reported(receiverThere);
}
// Sleeps as sensor_node.h does, and sends an early report at once.
static void sleepMs(uint32_t ms) {
  const uint32_t start = millis();
  while (millis() - start < ms) {
    if (reportNow()) {
      early++;
      round();
    }
    CHECK(!fakePullUp);  // never left on: it would drain the battery
    delay(SLEEP_STEP_MS);
  }
}
static bool says(bool open, bool leftOpen, int count) {
  return last.values.count == 3 && last.values.get(sensorlink::kOpen, -1) == open && last.values.get(sensorlink::kLeftOpen, -1) == leftOpen &&
         last.values.get(sensorlink::kCount, -1) == count && last.values.list[0].code == sensorlink::kOpen;
}

int main() {
  setup();
  round();
  CHECK(says(false, false, 0));
  sleepMs(3600000);
  CHECK(early == 0);

  // Opened and shut
  shut = false;
  sleepMs(2000);
  CHECK(early == 1 && says(true, false, 1));
  sleepMs(60000);
  shut = true;
  sleepMs(2000);
  CHECK(early == 2 && says(false, false, 1));

  // A contact that chatters makes one opening of it
  shut = false;
  chatter = 5;
  sleepMs(3000);
  CHECK(early == 3 && says(true, false, 2));

  // Left open: warned once after five minutes, not before
  sleepMs(4 * 60000);
  CHECK(early == 3);
  sleepMs(70000);
  CHECK(early == 4 && says(true, true, 2));
  sleepMs(3600000);
  CHECK(early == 4);
  shut = true;
  sleepMs(2000);
  CHECK(early == 5 && says(false, false, 2));

  // Opened and shut again while the receiver was off: the count tells it afterwards
  receiverThere = false;
  shut = false;
  sleepMs(3000);
  shut = true;
  sleepMs(3000);
  receiverThere = true;
  sleepMs(1000);
  CHECK(says(false, false, 3));
  early = 0;
  sleepMs(60000);
  CHECK(early == 0);

  // 0 minutes: never warn
  fakeDoorDelayMin = 0;
  shut = false;
  sleepMs(3 * 3600000);
  CHECK(early == 1 && says(true, false, 4));
  // Switched on later, it counts the time that has passed already
  fakeDoorDelayMin = 120;
  sleepMs(1000);
  CHECK(early == 2 && says(true, true, 4));
  shut = true;
  sleepMs(2000);

  // The board's clock goes back to 0 at 4194303999 ms. A door that was just opened is not left open.
  fakeDoorDelayMin = 5;
  early = 0;
  fakeMs = 4194303000u;
  sleepMs(500);
  shut = false;
  sleepMs(500);
  fakeMs = 0;
  sleepMs(2 * 60000);
  CHECK(early == 1 && says(true, false, 5));
  sleepMs(4 * 60000);
  CHECK(early == 2 && says(true, true, 5));

  // An empty battery sends nothing
  fakeBatteryMv = 3200;
  shut = true;
  sleepMs(5000);
  CHECK(early == 2);
  fakeBatteryMv = 4000;
  sleepMs(1000);
  CHECK(early == 3 && says(false, false, 5));

  // Switched on with the door open: no opening is counted
  ContactWatch other(D7);
  shut = false;
  other.look(300000);
  CHECK(other.isOpen() && other.opens() == 0 && other.news());

  std::printf(failures ? "%d checks failed\n" : "All door sensor checks passed\n", failures);
  return failures != 0;
}
