/*
  UserIO - auxiliary code for the Jaguar MK1 line follower robot

    Created on: Nov, 2026
    Edited by Rec

  Copyright (C) 2026 JAGUAR.

  This code manages button inputs and LED control for the robot,
  handling user interactions and visual feedback through LEDs.

  This code is part of the JAGUAR repository.

  This program is free software: you can redistribute it and/or modify
  it under the terms of the GNU Affero General Public License as published
  by the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
  GNU Affero General Public License for more details.

  You should have received a copy of the GNU Affero General Public License
  along with this program. If not, see <https://www.gnu.org/licenses/>.
*/

bool readBttn_1() {
  return !((PINB & (1 << PINB3)) >> PINB3);  //  JAGUAR
}

bool readBttn_2() {
  return !((PINB & (1 << PINB4)) >> PINB4);
}

bool readReady() {
  return (PINB & (1 << PINB1)) >> PINB1;
}

bool readGo() {
  return (PINB & (1 << PINB0)) >> PINB0;
}

void setLED_A(byte _mode, bool _state) {
  if (_mode == DISPLAY_MODE) {
    PORTD = (PORTD & ~(1 << PORTD2)) | (_state << PORTD2);
  }
}

void setLED_B(byte _mode, bool _state) {
  if (_mode == DISPLAY_MODE) {
    PORTD = (PORTD & ~(1 << PORTD7)) | (_state << PORTD7);
  }
}

void setLED_C(byte _mode, bool _state) {
  if (_mode == DISPLAY_MODE) {
    PORTB = (PORTB & ~(1 << PORTB5)) | (_state << PORTB5);
  }
}

void setLEDS(byte _mode, bool _state) {
  if (_mode == DISPLAY_MODE) {
    PORTD = (PORTD & ~(1 << PORTD2)) | (_state << PORTD2);
    PORTD = (PORTD & ~(1 << PORTD7)) | (_state << PORTD7);
    PORTB = (PORTB & ~(1 << PORTB5)) | (_state << PORTB5);
  }
}

void confirmLEDAnimation() {
  byte _delay_time = 200;
  setLEDS(DISPLAY_MODE, LOW);
  delay(_delay_time);
  setLEDS(DISPLAY_MODE, HIGH);
  delay(_delay_time);
  setLEDS(DISPLAY_MODE, LOW);
  delay(_delay_time);
  setLEDS(DISPLAY_MODE, HIGH);
  delay(_delay_time);
  setLEDS(DISPLAY_MODE, LOW);
  delay(_delay_time);
}

void LedAnim(byte _pin, byte _cycles, int _time) {
  digitalWrite(_pin, LOW);
  delay(250);
  for (int i = 0; i < _cycles; i++) {
    digitalWrite(_pin, HIGH);
    delay(_time);
    digitalWrite(_pin, LOW);
    delay(_time);
  }
}
