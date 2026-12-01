/*
 * APSC 101 Example Sketch Fall 2026
 * 
 * M.Malik for APSC 101: 03-Nov-2026
 * 
 * Simple calibration code for pH Sensor.
 * This code is similar to the pH_Test Code, without the offset part
 * It is only  meant to collect the raw voltage which can later be used to calculate the offset and slope values
 * 
 * You will Need to run this Calibration Code to get raw Voltage values for both pH = 4 and pH = 7 buffer solutions
 * 
*/

#define phPin A3 //Must be Analog Pin. Remember to change this Pin if you plug in your sensor to another Analog Pin.

void setup() 
{
  Serial.begin(9600);
  Serial.println("Run this Code once for pH = 7 and repeat for pH = 4...");
  Serial.println("Record the Voltage values as v7 and v4 respectively");

}

void loop() 
{
  unsigned int filtered_volt = 0;
  
/*
* Given the nature of the pH Sensor, it can introduce a lot of inconsistent values
* and noise in the data. So we need to collect a few samples first and average them
* and use that value for further calculations. 
* This helps mitigate sudden fluctuations in the voltage value
*
* For example, we will collect 30 values. You can increase this to get more precision
* Or reduce it to get faster output
*/
  for(int i = 0; i < 30; i++) 
  {
    filtered_volt += analogRead(phPin);
    delay(10);
  }
  
  // Now we calculate the average and convert to Voltage
  // The analogRead() function returns a 10bit value 0-1023 based on the Arduino Mega's ADC
  // This operation converts the 0-1023 analog value into 0-5V value.
  float voltage = ((float)filtered_volt / 30.0) * (5.0 / 1023.0);

  Serial.print("Voltage Reading = ");
  Serial.print(voltage, 3);
  Serial.println(" V");
  
  delay(1000); 
}


// 4: 4.376
// 7: 3.847