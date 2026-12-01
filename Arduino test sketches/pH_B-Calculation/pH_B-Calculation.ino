/*
 * APSC 101 Example Sketch Fall 2026
 * 
 * M.Malik for APSC 101: 03-Nov-2026
 *
 * You will need to study this code and integrate the pH_calc() function 
 * along with the calculation for sensor and offset based on v4 and v7 in your own code
 *
 * The calculations for the pH were adpted from the approach mentioned in this video:
 * https://www.youtube.com/watch?v=pGmRHGTXPqw
 * Please review the video to get an understanding on what the calculations mean
*/

#define phPin A3 //Must be Analog Pin. Remember to change this Pin if you plug in your sensor to another Analog Pin.


// Enter Your actual values for v4 and v7 from the Calibration Code here: 
// These are place holder values, replace with your actual value

const float v7 = 3.847; 
const float v4 = 4.376;

// This part automatically calculates the slope and offset values
// These values are used below in the 
const float slope = (7.0 - 4.0) / (v7 - v4);        // Will be a negative value between -5 to -7      
const float calibrationOffset = 7.0 - (slope * v7); // Will be a positive value Can be between 14-21

void setup() {
  Serial.begin(9600);
  Serial.println("Sample pH Calculation after inputting calibration values");

  Serial.print("Calculated Slope: "); 
  Serial.println(slope, 2);
  Serial.print("Calculated calibrationOffset: "); 
  Serial.println(calibrationOffset, 2);
  Serial.println("=====================================");

}

void loop() 
{
  float pH_Value = pH_calc();

  Serial.print("pH Value = "); 
  Serial.println(pH_Value, 2);

  delay(1000); 
}

float pH_calc() 
{
  float voltage = analogRead(phPin) * (5.0 / 1023.0);

  //This line uses the slope and offset to convert the voltage to pH
  float pH = (slope * voltage) + calibrationOffset; // Similar to y = mx + c
  
  return pH;
}