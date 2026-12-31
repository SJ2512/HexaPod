# Omicron

> An 18-DOF hexapod. Side project, still in progress. The robot and the servo board are other people's designs. I printed, assembled and wired them.

I like spiders, and I wanted to get a spider robot moving.

## Where it is now

- Printed in PETG and assembled, with all 18 servos mounted and wired.
- So far I am moving servos: the waist servos on their own, and the waist and shoulder servos together.
- It does not walk yet.

The test code in this repo moves only the waist and shoulder servos. It is AI-generated.

## Hardware

| Part | Details |
|---|---|
| Legs | 6, with 3 servos each |
| Servos | 18 x MG996R |
| Controller | Arduino Mega |
| Servo board | HowToMechatronics design, mounted on top of the Mega |
| Frame | 3D printed in PETG |

## Next

- Move the knee servos and get it walking.

## Credits

- **Robot design:** [Hexapod Spider Robot with Servo & Arduino](https://makerworld.com/en/models/1973965-hexapod-spider-robot-with-servo-arduino) by Emre Kalem (MakerWorld, Standard Digital File License). Get the print files from that page; they are not in this repo.
- **Servo board:** [Arduino Ant Hexapod Robot](https://howtomechatronics.com/projects/arduino-ant-hexapod-robot/) by Dejan, HowToMechatronics.
