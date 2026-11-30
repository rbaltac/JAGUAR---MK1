/*
  Motors - auxiliary code for the Jaguar MK1 line follower robot

    Created on: Nov, 2026
    Edited by Rec

  Copyright (C) 2026 JAGUAR.

  This code contains motor control functions for the line-following
  differential drive method. It controls the impeller motor and
  includes a testing routine.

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

void setImpeller(int _pwm) {
  if (areMotorsEnabled) {
    analogWrite(PIN_PWM_C, (_pwm >= 0 && _pwm <= 255) ? _pwm : 0);
  }
}

void setMotorA(int _pwm) {
  if (areMotorsEnabled) {
    analogWrite(PIN_PWM_A, abs(_pwm));

    PORTD = (_pwm > 0)   ? (PORTD & ~(1 << PORTD3))  //  forward
            : (_pwm < 0) ? (PORTD | (1 << PORTD3))   //  reverse
                         : PORTD;                    //  no change
  }
}

void setMotorB(int _pwm) {
  if (areMotorsEnabled) {
    analogWrite(PIN_PWM_B, abs(_pwm));

    PORTD = (_pwm > 0)   ? (PORTD & ~(1 << PORTD4))  //  forward
            : (_pwm < 0) ? (PORTD | (1 << PORTD4))   //  reverse
                         : PORTD;                    //  no change
  }
}

void testMotors(int _pwm, int _time) {
  delay(500);

  consoleLine("*MOTOR A+*");
  setMotorA(_pwm);
  setLED_A(DISPLAY_MODE, HIGH);
  delay(_time);
  setMotorA(0);
  setLED_A(DISPLAY_MODE, LOW);
  delay(_time + 1500);
  consoleLine("*MOTOR A-*");
  setMotorA(-_pwm);
  setLED_A(DISPLAY_MODE, HIGH);
  delay(_time);
  setMotorA(0);
  setLED_A(DISPLAY_MODE, LOW);
  delay(_time + 1500);

  consoleLine("*MOTOR B+*");
  setMotorB(_pwm);
  setLED_B(DISPLAY_MODE, HIGH);
  delay(_time);
  setMotorB(0);
  setLED_B(DISPLAY_MODE, LOW);
  delay(_time + 1500);
  consoleLine("*MOTOR B-*");
  setMotorB(-_pwm);
  setLED_B(DISPLAY_MODE, HIGH);
  delay(_time);
  setMotorB(0);
  setLED_B(DISPLAY_MODE, LOW);
  delay(_time + 1500);

  consoleLine("SELECT OPERATION> TEST WHEEL MOTORS[1] / TEST IMPELLER[2]");
}
