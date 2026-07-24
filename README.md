## STM32 Step Counter
This is a step counter project designed for STM32 NUCLEO64 board (MB2046) with an attached in-house designed daughterboard, made for [ENCE361 Embedded Systems 1](https://courseinfo.canterbury.ac.nz/GetCourseDetails.aspx?course=ENCE361&occurrence=26S1(C)&year=2026) at the University of Canterbury.

<img width="965" height="724" alt="IMG_3935" src="https://github.com/user-attachments/assets/60b1c5bb-3047-4c23-b907-52f8d31724f4" />

---

The project makes use of an OLED screen, joystick, inertial measurement unit, piezoelectric buzzer, potentiometer, LEDs and buttons to give the user visual and audible feedback on their progress towards their set step count goal. The step counter gives the user a visual representation of their progress towards their step goal.\
The user can switch through different states on the UI to show their progress as a distance in yards/meters, or as a percentage/fraction of the goal, the user may also switch to a GUI state where they can change their set goal by increments of 50 steps using a potentiometer.\
When the step goal is reached, the user will be notified visually on the UI and audibly through the piezoelectric buzzer.
