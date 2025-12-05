
#include <Pixy2.h>


#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include <Adafruit_Sensor.h> // Base class for Adafruit sensors
#include <Adafruit_BNO055.h>

// Called this way, it uses the default address 0x40
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

Adafruit_BNO055 bno = Adafruit_BNO055(55, 0x28);

// Optionally, you can set a different I2C address if you've changed it with jumpers
// Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x41);

Pixy2 pixy;

void setup() {
  Serial.begin(9600);
  Serial.println("Adafruit PCA9685 Servo Driver Test!");

  pwm.begin();
  pwm.setPWMFreq(50);  // Set the PWM frequency to 50Hz for standard servos


  

  pixy.init();





  if(!bno.begin())
  {
    /* There was a problem detecting the BNO055 ... check your connections */
    Serial.print("No BNO055 detected, Check wiring or I2C address");
    
  }


  
}

void recenter()
{
  setServoPosition(0, 90);//center 90  140 for back 40 
  setServoPosition(1, 40);
  setServoPosition(2, 90);//40 for backward   90  center
  setServoPosition(3, 80);
  setServoPosition(4, 60);
  setServoPosition(5, 90);//40 for forward  140 for backward    90 center
  setServoPosition(6, 60);//70 center
  setServoPosition(7, 90);//center 90    50 for back
  
  }

void checkBalance()
{
  sensors_event_t event;
  bno.getEvent(&event);
  if((float)event.orientation.y > 15 || (float)event.orientation.z > 15 || (float)event.orientation.y < -15 || (float)event.orientation.z < -15)
  {
    recenter();
    } 
}

void loop() {


  // Get a new sensor event
  sensors_event_t event;
  bno.getEvent(&event);

  /* Display the floating point data */
  Serial.print("Orientation: ");
  Serial.print((float)event.orientation.x);
  Serial.print(" | ");
  Serial.print((float)event.orientation.y);
  Serial.print(" | ");
  Serial.print((float)event.orientation.z);
  Serial.println("");
  

  // Example: Move servo on channel 0 to 90 degrees
  setServoPosition(0, 90);//center 90  140 for back 40 
  setServoPosition(1, 40);
  setServoPosition(2, 90);//40 for backward   90  center
  setServoPosition(3, 80);
  setServoPosition(4, 60);
  setServoPosition(5, 90);//40 for forward  140 for backward    90 center
  setServoPosition(6, 60);//70 center
  setServoPosition(7, 90);//center 90    50 for back
  
  delay(500);

  pixy.ccc.getBlocks();

  
  
  // If there are detect blocks, print them!
  if (pixy.ccc.numBlocks)
  {

    int x = pixy.ccc.blocks[0].m_x;


    if(x < 15 && x > -15)
 
    {
  
      setServoPosition(3, 110);

      checkBalance();

      


      delay(500);

      setServoPosition(2, 140);

      checkBalance();


      delay(500);



      setServoPosition(3, 80);

      checkBalance();



      delay(500);

      setServoPosition(4, 100);

      checkBalance();
  

      delay(500);

      setServoPosition(7, 140);

      checkBalance();


      delay(500);

      setServoPosition(4, 60);

      checkBalance();
  

      delay(500);


      setServoPosition(7, 90);
      setServoPosition(2, 90);

      setServoPosition(0, 150);
      setServoPosition(5, 150);

      checkBalance();


      delay(500);

      setServoPosition(1, 70);

      checkBalance();

      delay(500);

      setServoPosition(0, 40);

      checkBalance();

      delay(500);

      setServoPosition(1, 40);

      checkBalance();

      delay(500);

      setServoPosition(6, 100);

      checkBalance();

      delay(500);

      setServoPosition(5, 40);

      checkBalance();

      delay(500);

      setServoPosition(6, 60);

      checkBalance();


      delay(500);

      setServoPosition(0, 90);
      setServoPosition(5, 90);

      setServoPosition(7, 40);
      setServoPosition(2, 40);

      checkBalance();

      delay(500);

      setServoPosition(4, 100);

      checkBalance();

      delay(500);

      setServoPosition(7, 90);

      checkBalance();

      delay(500);

      setServoPosition(4, 60);

      checkBalance();
 
 
 
  

 


      delay(500);

      }else if(x > 15)
      {
          setServoPosition(3, 110);

          checkBalance();


          delay(500);

          setServoPosition(2, 40);

          checkBalance();


          delay(500);



          setServoPosition(3, 80);

          checkBalance();


          delay(500);

          setServoPosition(4, 100);

          checkBalance();
  

          delay(500);

          setServoPosition(7, 140);

          checkBalance();


          delay(500);

          setServoPosition(4, 60);

          checkBalance();

          delay(500);

          setServoPosition(1, 70);

          checkBalance();

          delay(500);

          setServoPosition(0, 40);

          checkBalance();

          delay(500);

          setServoPosition(1, 40);

          checkBalance();


          setServoPosition(6, 100);

          checkBalance();

          delay(500);

          setServoPosition(5, 140);

          checkBalance();

          delay(500);

          setServoPosition(6, 60);

          checkBalance();
        
        
      }else if(x < -15)
      {
          setServoPosition(3, 110);

          checkBalance();


          delay(500);

          setServoPosition(2, 140);

          checkBalance();


          delay(500);



          setServoPosition(3, 80);

          checkBalance();


          delay(500);

          setServoPosition(4, 100);

          checkBalance();
  

          delay(500);

          setServoPosition(7, 40);

          checkBalance();


          delay(500);

          setServoPosition(4, 60);

          checkBalance();

          delay(500);

          setServoPosition(1, 70);

          checkBalance();

          delay(500);

          setServoPosition(0, 140);

          checkBalance();

          delay(500);

          setServoPosition(1, 40);

          checkBalance();


          setServoPosition(6, 100);

          checkBalance();

          delay(500);

          setServoPosition(5, 40);

          checkBalance();

          delay(500);

          setServoPosition(6, 60);

          checkBalance();






          

          
        
        
        
      }
  
 
  }

 
}

// Function to set servo position in degrees
void setServoPosition(uint8_t servoChannel, int degrees) {
  // Map degrees (0-180) to pulse width values (e.g., 150-600 for typical servos)
  // These values might need adjustment for your specific servos
  int pulse = map(degrees, 0, 180, 150, 600); 
  pwm.setPWM(servoChannel, 0, pulse);
}
