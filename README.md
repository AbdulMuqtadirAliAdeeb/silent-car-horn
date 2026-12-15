# Silent Car Horn
Rebuilt in 2026 as a reimplementation of an earlier project. Not yet tested on hardware.

Two Arduino Unos, each with an RF transmitter and receiver (ASK). The car sends an alert; the pedestrian unit vibrates and replies. Install the RadioHead library, then upload `car/car.ino` and `pedestrian/pedestrian.ino` to separate boards.
