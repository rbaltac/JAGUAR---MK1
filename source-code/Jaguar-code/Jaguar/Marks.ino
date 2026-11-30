/*
  Marks - auxiliary code for the Jaguar MK1 line follower robot

    Created on: Nov, 2026
    Edited by Rec

  Copyright (C) 2026 JAGUAR

  This code detects track marks and ensures proper timing
  and response while providing visual feedback via LEDs.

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

void updateMarkState() {
  for (byte i = 0; i < 2; i++) {
    // Set timer on rising edge
    if (sensorValues[INDEX_MS0 + i] && !pastMarkSensorValues[i]) {
      markDetectedTime[i] = currentTime;
      markState[i] = true;

      isOffEnabled = i ? true : false;

      addHeader(String(i) + " MARK ON");
    }

    // Reset timer
    if (markState[i]) {
      addMessage("\teTime(L): " + String(currentTime - markDetectedTime[0]));

      if (!i) {
        isOffEnabled = false;
      }

      if (currentTime - markDetectedTime[i] >= _markTimer_) {
        markState[i] = false;

        if (i && isOffEnabled &&
            currentTime - startTime >= 1000 &&
            (_crossWarningMethod_ ? !crossWarning : true)) {
          isEnabled = false;
        }

        addHeader(String(i) + " MARK OFF");
      }
    }
  }

  // Display rising and falling edges
  if (sensorValues[INDEX_MS0] && !pastMarkSensorValues[0]) {
    setLED_A(DM_MARK_EDGES, HIGH);
  } else if (!sensorValues[INDEX_MS0] && pastMarkSensorValues[0]) {
    setLED_A(DM_MARK_EDGES, LOW);
  }

  if (sensorValues[INDEX_MS1] && !pastMarkSensorValues[1]) {
    setLED_B(DM_MARK_EDGES, HIGH);
  } else if (!sensorValues[INDEX_MS1] && pastMarkSensorValues[1]) {
    setLED_B(DM_MARK_EDGES, LOW);
  }

  setLED_A(DM_MARK_TIMERS, markState[0]);
  setLED_B(DM_MARK_TIMERS, markState[1]);
}
