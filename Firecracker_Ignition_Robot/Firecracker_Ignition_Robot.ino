/*
Code Name: Firecracker Ignition Robot
Author: RoboSiddhi

⚠ Warning

This project and its code are shared for learning and personal use only.  
Commercial use, redistribution, or selling (in any form) of this code or
project is not allowed without proper permission.  

                                                                                 .                 
              !^           .   ..   ..            
              ??^~~~^.      ....:....             
             :P5J?7?JY5.   ...^:::^..             
            .BG5JY75&JYG   ...^:::^..             
            .BBBP57?YYYG.   ....::::              
             :YBBGYJ??Y?   .  .^ YGGY.            
              :!BBBBY!:       .G??5BP^            
            ~GP5P5??77!7:    .^J55Y!              
           ^#57!7#5777!?57~:~77JG~                
           ?#G5PB#57777!B5GG5YPJ.                 
          .BGYY&&BPY???J!!Y5Y7:                   
          :7!~!7777!!!!^     
                               
Description:  Firecracker Ignition Robot is A simple Arduino Uno based robot using 1 servo 
HC-05 , L298N motor driver, 4 BO motors with wheels, and a 2-cell 18650 battery pack.
The hc-05 detect the signal and Arduino controls the motors & servo to ignite the cracker. 
Great for
learning robotics, DIY projects, and basic STEM applications.
*/
#include <Servo.h>
#include <SoftwareSerial.h>

SoftwareSerial BT(11,10);  // RX, TX for Bluetooth
Servo myservo;

// Motor driver pins
    
        #define IN1 2
        #define IN2 3
        #define IN3 4
        #define IN4 5

// Motor state

        bool forwardState = false;
        bool backwardState = false;
        bool leftState = false;
        bool rightState = false;

// Servo state

        int servoAngle = 90;
        void setup() {
        Serial.begin(9600);
        BT.begin(9600);
        pinMode(IN1, OUTPUT);
        pinMode(IN2, OUTPUT);
        pinMode(IN3, OUTPUT);
        pinMode(IN4, OUTPUT);
  
myservo.attach(9);
myservo.write(servoAngle);
  
        Serial.println("Bluetooth Car Ready!");
}

        void loop() 
{
  
// Read Bluetooth commands
      
        if (BT.available()) {
        char command = BT.read();
        Serial.println(command);
        switch (command) 
{
      
// Motor commands

      case 'F': forwardState = true; backwardState = leftState = rightState = false; break;
      case 'B': backwardState = true; forwardState = leftState = rightState = false; break;
      case 'L': leftState = true; forwardState = backwardState = rightState = false; break;
      case 'R': rightState = true; forwardState = backwardState = leftState = false; break;
      case 'S': forwardState = backwardState = leftState = rightState = false; break;

// Servo commands

      case '1': servoAngle = 0; break;
      case '2': servoAngle = 90; break;
      case '3': servoAngle = 180; break;
      
}
 }

// Update motors
   updateMotors();

// Update servo

     myservo.write(servoAngle);
}

     void updateMotors() 
{
     if (forwardState) 
     
  {
    
     digitalWrite(IN1, HIGH); 
     digitalWrite(IN2, LOW);
     digitalWrite(IN3, HIGH); 
     digitalWrite(IN4, LOW);
     
} 

     else if (backwardState)
     
 {
  
     digitalWrite(IN1, LOW);
     digitalWrite(IN2, HIGH);
     digitalWrite(IN3, LOW); 
     digitalWrite(IN4, HIGH);
     
} 

     else if (leftState) 
 
{
  
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    
  } 
  
 
    else if (rightState)
    
{
  
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
    
  }
  
  else 
  
  {
    
    // Stop
    digitalWrite(IN1, LOW); 
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW); 
    digitalWrite(IN4, LOW);
    
  }
}
