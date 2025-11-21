# Color_Sensor_Project
“A color detection system using the TCS3200 sensor and Wemos D1 Mini. The sensor reads RGB light intensity as frequency pulses, the microcontroller interprets them into color values, and the I²C LCD displays the detected color and its RGB readings.”

Please Note:
The respective thresholds present in the code varies with aspects like sensor, surrounding lights, and quality of color.
If you are planning on making this project...
1) Prepare a stable test environment
Use a fixed mount so sensor color sample distance and angle never change.
Eliminate ambient variability: test in the same room, at the same time, or use a small box/enclosure with an internal diffused LED (stable white light) to illuminate samples uniformly.
Use consistent sample surfaces (paper, painted chip, etc.). Glossy surfaces change readings.

2) Safe power setup (important)
Power the Wemos D1 Mini (ESP8266) at 5 V USB input; it regulates to 3.3 V.
Power the TCS3200 at 3.3 V if possible to avoid 5 V on the OUT pin (ESP pins are not 5 V tolerant). If you must power TCS3200 at 5 V, add a level shifter or a simple series resistor + clamp to protect the Wemos input.
Use common ground between modules.

3) Use the serial monitor to observe the frequencies of RGB on the color shown to the sensor for calibration and set thresholds accordingly.
For accurate and fast detection keep +/- 5 units of margin for errors.
