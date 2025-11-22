/*----------------------------------------------------------------------------*/
/*                                                                            */
/*    Module:       main.cpp                                                  */
/*    Author:       alejandro                                                 */
/*    Created:      5/1/2025, 10:46:16 AM                                     */
/*    Description:  V5 project                                                */
/*                                                                            */
/*----------------------------------------------------------------------------*/

#include "vex.h"

using namespace vex;

// A global instance of competition
competition Competition;

// define your global instances of motors and other devices here
//This initialized our pneumatic
//Basic motors used for our intake and our scoring
motor Intake = motor(PORT8);
//motor 9 and 10 are half motors                               
motor Outtake = motor(PORT9, ratio18_1);
motor Box = motor(PORT10, ratio18_1,true);
//Drivetrain Motors for the left side(Remember to look at leftmotor number 3 to fix port)
motor LeftDrive1 = motor(PORT20,ratio6_1,true);
motor LeftDrive2 = motor(PORT19,ratio6_1,true);
motor LeftDrive3 = motor(PORT18,ratio6_1);

motor_group LeftDrive = motor_group({LeftDrive1, LeftDrive2, LeftDrive3});

//Drivetrain Motors for the right side(Remember to look at the right motor number 3 to fix port)
motor RightDrive1 = motor(PORT12,ratio6_1);
motor RightDrive2 = motor(PORT11,ratio6_1);
motor RightDrive3 = motor(PORT13,ratio6_1,true);
//grouping the right side of the motors
motor_group RightDrive = motor_group({RightDrive1, RightDrive2, RightDrive3});

//Drivetrain
drivetrain chassis = drivetrain(LeftDrive, RightDrive, 260, 260, 40, mm, (36.0/60.0));

//Initializes the controller
controller Controller = controller();

//values for the intake
int intakeState = 0;

void intakeForward(){
  if (intakeState == 0)
  {
    intakeState = 1;
  }
  else
  {
    intakeState = 1;
  }
  if (intakeState == 1)
  {
    Intake.spin(forward);
  }
  else
  {
    Intake.stop();
  }
  
  
}
void intakeReverse()
{
  if (intakeState == 0)
  {
    intakeState = -1;
  }
  else
  {
    intakeState = 0;
  }
  if (intakeState == -1)
  {
    Intake.spin(reverse);
  }
  else
  {
    Intake.stop();
  }

}
//This is a test function that is purely for the purpose of the if statements not working
//These funtions are purely for test purposes incase the if statements do not work

/*---------------------------------------------------------------------------*/
/*                          Pre-Autonomous Functions                         */
/*                                                                           */
/*  You may want to perform some actions before the competition starts.      */
/*  Do them in the following function.  You must return from this function   */
/*  or the autonomous and usercontrol tasks will not be started.  This       */
/*  function is only called once after the V5 has been powered on and        */
/*  not every time that the robot is disabled.                               */
/*---------------------------------------------------------------------------*/

void pre_auton(void) {

  // All activities that occur before the competition starts
  // Example: clearing encoders, setting servo positions, ...
}

/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                              Autonomous Task                              */
/*                                                                           */
/*  This task is used to control your robot during the autonomous phase of   */
/*  a VEX Competition.                                                       */
/*                                                                           */
/*  You must modify the code to add your own robot specific commands here.   */
/*---------------------------------------------------------------------------*/

void autonomous(void) {
  // ..........................................................................
  // Insert autonomous user code here.
  // ..........................................................................
  Intake.setVelocity(80,percent);
  Box.setVelocity(80,percent);
  Outtake.setVelocity(80,percent);
  chassis.setDriveVelocity(60,percent);
  chassis.setTurnVelocity(80,percent);
  
  Intake.spin(reverse);
  Box.spin(forward);
  chassis.driveFor(570, mm);
  wait(2,seconds);
  Intake.stop();
  Box.stop();
  chassis.turnFor(50,degrees);
  wait(0.5,seconds);
  chassis.driveFor(360,mm);
  wait(1.5,seconds);
  Box.spin(reverse);
  Intake.spin(forward);
  wait(5,seconds);
  Box.stop();
  Intake.stop();



}

/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                              User Control Task                            */
/*                                                                           */
/*  This task is used to control your robot during the user control phase of */
/*  a VEX Competition.                                                       */
/*                                                                           */
/*  You must modify the code to add your own robot specific commands here.   */
/*---------------------------------------------------------------------------*/


void usercontrol(void) {
  // User control code here, inside the loop
  while (1) {
    // This is the main execution loop for the user control program.
    // Each time through the loop your program should update motor + servo
    // values based on feedback from the joysticks.
    Intake.setVelocity(80,percent);
    Box.setVelocity(80,percent);
    Outtake.setVelocity(80,percent);
    // ........................................................................
    // Insert user code here. This is where you use the joystick values to
    // update your motors, etc.
    // ........................................................................
    while (true)
    {
      //This sets the velocity of the motors to 80 percent of their max speed  
      //sets the velocity for the left and right drivetrain motors
      int right = Controller.Axis2.position();
      int left = Controller.Axis3.position();

      RightDrive.setVelocity(right, percent);
      LeftDrive.setVelocity(left, percent);
      
      //allows the left motors to spin whenever the left joystick is moved up or down
      if (left > 5)
      {
        LeftDrive.spin(forward);
      }
      else if (left < -5)
      {
        LeftDrive.spin(forward);
      }else if (left < 5 && left > -5 )
      {
        LeftDrive.stop();
      }
      
      //moves the right motors if the right joystick is moved either up or down
      if (right > 5)
      {
        RightDrive.spin(forward);
      }
      else if (right < -5)
      {
        RightDrive.spin(forward);
      } 
      else if (right < 5 && right > -5 )
      {
        RightDrive.stop();
      }
    
    
    //allows us to use the intake motor when l1 or l2 are being pressed
    //When L1 is being pressed we can score on the top goal
        if (Controller.ButtonL1.pressing())
        {
          Intake.spin(reverse);
          Box.spin(reverse);
          Outtake.spin(reverse);
        }
        //When L2 is being pressed we can score on the middle goal
        else if (Controller.ButtonL2.pressing())
        {
          Intake.spin(reverse);
          Box.spin(reverse);
          Outtake.spin(forward);
        }
        //This allows us to intake the balls
        else if  (Controller.ButtonR1.pressing())
        {
          Intake.spin(reverse);
          Box.spin(forward);
        }
        //This outtakes the balls
        else if (Controller.ButtonR2.pressing())
        {
          Intake.spin(forward);
          Box.spin(reverse);
        }
        else 
        {
          Intake.stop();
          Box.stop();
          Outtake.stop();
        }
        
        
        // TURN THIS INTO A FUNTION IN ORDER FOR IT TO WORK -- ALSO REMEMBER TO DO THE PREVIOUS FUNCTIOn TOO
        //When R1 is being Pressed it spins the motor to be able to intake the balls into the basket
        //if (Controller.ButtonR1.pressing())
        //{
        //  Intake.spin(reverse);
        //  Box.spin(forward);
        //}
        //This ejects the balls from the basket
        //else if (Controller.ButtonR2.pressing())
        //{
        //  Intake.spin(forward);
        //  Box.spin(reverse);
        //}
        //This makes sure that the motors do not rotate whenever there is no input
        //else
        //{
        //  Intake.stop();
        //  Box.stop();
        //}
        
        
        
    }

    wait(20, msec); // Sleep the task for a short amount of time to
                    // prevent wasted resources.
  }
}

//
// Main will set up the competition functions and callbacks.
//
int main() {
  // Set up callbacks for autonomous and driver control periods.
  Competition.autonomous(autonomous);
  Competition.drivercontrol(usercontrol);

  // Run the pre-autonomous function.
  pre_auton();

  // Prevent main from exiting with an infinite loop.
  while (true) {
    wait(100, msec);
  }
}
