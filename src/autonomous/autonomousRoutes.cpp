#include "autonomous_headers/autonomousRoutes.h"
#include "autonomous_headers/distanceAlgo.hpp"
#include "lemlib/pid.hpp"
#include "pros/misc.h"
#include "pros/motors.h"
#include "pros/rtos.h"
#include "subs_headers/intakes.h"
#include "subs_headers/tongue.h"
#include "config.hpp"
#include "globals.h"// IWYU pragma: keep
#include "pros/misc.h"
using namespace Robot;
using namespace Robot::Globals;
using namespace Robot::Config;

// 47.5, 47.5 for distance reset coordinates


AutonomousRoutes::AutonomousRoutes() {}
// NEEDS TUNING
void AutonomousRoutes::right7blocks() {
 // setting pose for autonomous route
    chassis.setPose(-49.5,-16.9,270);
    subsystem.intake.setMode(Intake::STORE);
    //heading to three balls + intake + tongue out
    //chassis.turnToPoint(-23.4,-23,500,{.forwards=false});
    chassis.moveToPoint(-26,-25,450,{.forwards=false, .minSpeed = 120, .earlyExitRange = 2});
    pros::delay(450);
    tonguemech.toggle();

    //turn around, tongue out still 
    //chassis.turnToPoint(-48.7,-48.3,500,{.forwards=false});
    // chassis.turnToHeading(315,200); //take this out and motion chain -48.7 to matchloader
    // chassis.moveToPoint(-48.7,-48.3,800,{false});


   // match load
    chassis.moveToPose(-65.5,-47.5, 90, 800,{.forwards=false,.lead = 0.5, .minSpeed = 127, .earlyExitRange = 4});
    chassis.moveToPoint(-70,-47.5,500,{.forwards=false, .maxSpeed = 127,.minSpeed=120, .earlyExitRange = 1}, false);//heading: 270
        chassis.moveToPoint(-70,-47.5,600,{.forwards=false, .maxSpeed=70, .minSpeed = 50}, false);//heading: 270

        pros::delay(100);
                chassis.moveToPoint(-72.5,-47.5,200,{.forwards=false, .maxSpeed=60, .minSpeed = 30}, false);//heading: 270


    // pros::delay(500);
  //score in long goal  
    // chassis.turnToPoint(-30.7,-47.1,500,{.forwards=true});
    chassis.moveToPoint(-30.7,-47.5,600,{.forwards=true, .minSpeed = 110}, false);
    // pros::delay(50);
    subsystem.intake.setMode(Intake::LONG_GOAL);
    chassis.moveToPoint(-25.7,-47.5,1100,{.forwards=true, .maxSpeed = 40, .minSpeed = 30,}, false);
    tonguemech.toggle();
    subsystem.intake.setMode(Intake::STORE);

  //wing
    // chassis.turnToPoint(-34.9, -36.1,500,{.forwards=true});
    chassis.moveToPoint(-35.9, -38.2, 500, {.forwards=false, .minSpeed = 125,.earlyExitRange = 5});//heading: 270
    chassis.moveToPose(-14.8,-41.5,90, 300, {.forwards=true,  .minSpeed = 110});//heading: 270
    chassis.moveToPoint(-14.8,-41.7,500,{.forwards=true, .minSpeed = 110, .earlyExitRange = 4});//heading: 270

    // chassis.turnToPoint(-14.8,-37.2,400,{.forwards=true});
    // chassis.moveToPoint(-14.8,-37.2,800,{.forwards=true});//heading: 270
  chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
   
}

// NEEDS TUNING
void AutonomousRoutes::left7blocks() {
  // setting pose for autonomous route
    chassis.setPose(-49.5,17.3,270);
    subsystem.intake.setMode(Intake::STORE);
  //3 balls + tongue out
    // chassis.turnToPoint(-22.9,22.7,500,{.forwards=false});
    chassis.moveToPoint(-26.9, 27.8, 650,{.forwards=false});
    pros::delay(350);
    tonguemech.toggle();
//turn around, keep tongue out
    // chassis.turnToPoint(-47, 48.3, 500,{.forwards=false});
    chassis.turnToHeading(135,400);
    chassis.moveToPoint(-47,51,800,{.forwards=false});//heading: 270
//match load
    chassis.turnToPoint(-66.5,53,400,{.forwards=false});
    chassis.moveToPoint(-67.5,53,1200,{.forwards=false});//heading: 270
    // chassis.moveToPoint(-71.5,53,800,{.forwards=false});//heading: 270

  //score in long goal
    // chassis.turnToPoint(-30.8,47.8,500,{.forwards=true});
    chassis.moveToPoint(-29.8,53,900,{.forwards=true, .maxSpeed = 70,.minSpeed = 50}, false);//heading: 270
    subsystem.intake.setMode(Intake::LONG_GOAL);
    chassis.moveToPoint(-25.8,53,1500,{.forwards=true, .maxSpeed = 50,.minSpeed = 30}, false);//heading: 270
    tonguemech.toggle();
  //wing
    // chassis.turnToPoint(-34,56.6,500,{.forwards=false});
    chassis.moveToPoint(-38,61.5,1000,{.forwards=false});//heading: 270

    chassis.turnToHeading(90,350);
    chassis.moveToPoint(-13.3,61.5,600,{.forwards=true, .minSpeed = 100, .earlyExitRange = 3});//heading: 270
  chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
}


// NOT FINISHED
void AutonomousRoutes::right36() {
//starting position
  chassis.setPose(-48.9, -16.7, 0); //because we are facing backwards we put 180 as where we are facing 
  chassis.moveToPoint(-48.3, -48.3, 1100, {.forwards=false, .maxSpeed=75}, false);
// tongue out + match load
  tonguemech.toggle();
  subsystem.intake.setMode(Intake::STORE);
  chassis.turnToPoint(-60.4, -48.3, 550, {.forwards=false, .maxSpeed=70}, false);
  chassis.moveToPoint(-60.4, -48.3, 1700, {.forwards=false, .maxSpeed=70}, false);
//long goal score
  chassis.moveToPoint(-27, -48.3, 1100, {.forwards=true}, false);
  subsystem.intake.setMode(Intake::LONG_GOAL);

  // pros::delay(1500);
  subsystem.intake.waitForOpponentColorOrTimeout(2500);
  tonguemech.toggle();
  subsystem.intake.setMode(Intake::STORE);
//mid 3 blocks + tongue out 
  chassis.turnToPoint(-23, -23, 500, {.forwards=false});
  subsystem.intake.setMode(Intake::MID_GOAL);
  pros::delay(300);
  chassis.moveToPoint(-23, -23, 1000, {.forwards=false});
  pros::delay(200);
  subsystem.intake.setMode(Intake::STORE);
  pros::delay(400);
  tonguemech.toggle();
  pros::delay(700);
  subsystem.intake.setMode(Intake::NONE);
  tonguemech.toggle();


  chassis.turnToPoint(-9, -13, 800, {.forwards=false});
  chassis.moveToPoint(-9, -13, 1000, {.forwards=false},false);
  subsystem.intake.setMode(Intake::OUTTAKE);
  pros::delay(700);
  //wing
  chassis.turnToPoint(-32, -41.5,  500, {.forwards=true});
  chassis.moveToPoint(-32, -41.5,  1000, {.forwards=true});

  chassis.turnToPoint(-11, -41.5, 500, {true});
  chassis.moveToPoint(-11, -41.5, 1000, {.forwards=true});
  chassis.turnToHeading(75,500);
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

}

// NOT STARTED
void AutonomousRoutes::left36() {
//starting position
  chassis.setPose(-48.9, 16.7, 180); //because we are facing backwards we put 180 as where we are facing 
  chassis.moveToPoint(-48.3, 48.3, 1000, {.forwards=false, .maxSpeed=90}, false);
// tongue out + match load
  tonguemech.toggle();
  subsystem.intake.setMode(Intake::STORE);
  chassis.turnToPoint(-60.4, 50.3, 500, {.forwards=false, .maxSpeed=70}, false);
  chassis.moveToPoint(-60.4, 50.3, 1000, {.forwards=false, .maxSpeed=70}, false);
//long goal score
  chassis.turnToPoint(-29, 50.3, 500, {.forwards=true});
  chassis.moveToPoint(-27, 50.3, 1000, {.forwards=true}, false);
  subsystem.intake.setMode(Intake::LONG_GOAL);

  pros::delay(1500);
  tonguemech.toggle();
  subsystem.intake.setMode(Intake::STORE);
//mid 3 blocks + tongue out 
  chassis.turnToPoint(-24, 26, 500, {.forwards=false});
  chassis.moveToPoint(-24, 26, 1000, {.forwards=false});
  pros::delay(250);
  tonguemech.toggle();
  pros::delay(600);
  tonguemech.toggle();


  chassis.turnToPoint(-12.5, 14, 800, {.forwards=true});
  chassis.moveToPoint(-12.5, 14, 1000, {.forwards=true},false);
  subsystem.intake.setMode(Intake::MID_GOAL);
  pros::delay(700);
  //wing
  chassis.turnToPoint(-32, 40.5,  500, {.forwards=false});
  chassis.moveToPoint(-32, 40.5,  1000, {.forwards=false});

  chassis.turnToPoint(-14.3, 42.2, 500, {false});
  chassis.moveToPoint(-14.3, 42.2, 1000, {.forwards=false});
  chassis.turnToHeading(285,500);
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
}

// NEEDS TUNING
void AutonomousRoutes::soloAWP() {
  // AWP
  // START
  // chassis.setPose();
}




void AutonomousRoutes::skills() {

  prematches.skillsMode = true;


  chassis.setPose(-55, 0, 90);
  subsystem.intake.setMode(Intake::STORE);
  chassis.moveToPoint(-62, 0, 1000, {.forwards=false, .maxSpeed=90}, false);
  chassis.moveToPoint(-58, 0, 1000, {.forwards=true, .maxSpeed=90}, false);
  chassis.moveToPoint(-62, 0, 1000, {.forwards=false, .maxSpeed=90}, false);
  chassis.moveToPoint(-26,0,1000, {.forwards=true, .maxSpeed=90}, false);
  chassis.moveToPoint(-16, 16, 500, {.forwards=true});
  chassis.turnToPoint(-25, 25, 1000, {.forwards=false});
  chassis.moveToPoint(-20, 20, 1000, {.forwards=false}, false);

  chassis.moveToPoint(-14,14, 1000, {.forwards=true, .maxSpeed = 50}, false);
  subsystem.intake.setMode(Intake::MID_GOAL);

  pros::delay(1500);

  chassis.moveToPoint(-47.5, 47.5, 1000, {.forwards=false, .maxSpeed=90}, false);
  chassis.turnToHeading(180,500);




}

void AutonomousRoutes::left34endmid() {
  // setting pose for autonomous route
    chassis.setPose(-57,15, 270);
    //heading to three balls + intake + tongue out
    chassis.moveToPoint(-28.5, 21, 800, {false});//heading: 55.849 
    subsystem.intake.intake(6);
    pros::delay(550);
    tonguemech.toggle();
    pros::delay(500);
    //Turn around, keep tongue out.

    chassis.turnToPoint(-47, 46.8, 400, {false});
    chassis.moveToPoint(-47, 46.5, 1100, {false}); //heading: 270
    chassis.turnToPoint(-28, 46.5, 400);
    chassis.moveToPoint(-20, 46.5, 1000); //271.246
    pros::delay(950);
    subsystem.intake.intake(1);
    pros::delay(1300);

        chassis.moveToPoint(-75, 46.8, 1300, {false, 60}); //heading: 270

    // Stop intake first, go straight to long goal 
    //score in long goal 
  
    subsystem.intake.intake(6);
        chassis.moveToPoint(-47, 47, 1000, {true}); //heading: 270
          chassis.turnToPoint(-11.5, 11.5, 400);

        chassis.moveToPoint(-11.5, 11.5, 1600); //heading: 270
    pros::delay(1300);
    subsystem.intake.intake(2);
    pros::delay(1500);
    //Intake from match loader 

    tonguemech.toggle();
    chassis.moveToPoint(-35, 38.5, 800, {false});
    subsystem.intake.intake(6);
    chassis.turnToHeading(270,700);
    chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
    chassis.moveToPoint(-16, 38.5, 1000, {false});
    
}

void AutonomousRoutes::bothMid() {
      chassis.setPose(-57, -15, 270);
      chassis.moveToPoint(-28.7,-21.3,900, {false});
  subsystem.intake.intake(6);
  pros::delay(700);
  tonguemech.toggle();
  //intake long goal balls 
  chassis.moveToPoint(-11.5, -45.3, 950, {false});
  pros::delay(400);
  tonguemech.toggle();
  pros::delay(450);
  tonguemech.toggle();
  chassis.moveToPoint(-30,-30,800);
chassis.turnToHeading(225,400);
  chassis.moveToPoint(-48,-48,850);
  chassis.turnToHeading(90,600);
  chassis.moveToPoint(-65,-48,1000, {false, 70});
    // chassis.moveToPoint(-75,-49.5,500, {false, 65});

  subsystem.intake.intake(6);

  chassis.moveToPoint(-48,-49.5,500);
  
  chassis.turnToHeading(225,700);
  subsystem.intake.intake(0);
  tonguemech.toggle();

  chassis.moveToPoint(-16,-16,1400, {false, 70});
  pros::delay(1300);
  subsystem.intake.intake(5);
  pros::delay(1000);
    chassis.moveToPoint(-26, -25, 1200, {true});
    subsystem.intake.intake(6);

    chassis.turnToHeading(180,700);
    chassis.moveToPoint(-23, 24, 1400, {false, 90});
    chassis.turnToHeading(135,700);

        chassis.moveToPoint(-14,13, 1400, {true});
  pros::delay(1200);
  tonguemech.toggle();
  subsystem.intake.intake(2);

    
}

void AutonomousRoutes::rushleft() {
  chassis.setPose(-47.5,14, 180);
  chassis.moveToPoint(-47.5, 45, 800, {false, 90});
  subsystem.intake.intake(6);
  chassis.turnToHeading(90,350);
  tonguemech.toggle();
  chassis.moveToPoint(-70, 45, 950, {false, 70});
  chassis.moveToPoint(-20, 45, 1000, {true, 90});
  pros::delay(750);
  subsystem.intake.intake(1);
  pros::delay(1000);
  chassis.moveToPoint(-42, 45, 700, {false, 90});
chassis.turnToPoint(-32,53.5, 200);
chassis.moveToPoint(-32,53.5, 400);
chassis.turnToPoint(-10,53.5, 200);
  chassis.moveToPoint(-10, 53.5, 700, {true, 90});
    chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);


}

void AutonomousRoutes::rushright() {
  chassis.setPose(-47.5,-14, 0);
  chassis.moveToPoint(-47.5, -44, 800, {false, 90});
  subsystem.intake.intake(6);
  chassis.turnToHeading(90,350);
  tonguemech.toggle();
  chassis.moveToPoint(-70, -44, 1050, {false, 70});
  chassis.moveToPoint(-20, -44, 1000, {true, 90});
  pros::delay(750);
  subsystem.intake.intake(1);
  pros::delay(1000);
  chassis.moveToPoint(-42, -44, 700, {false, 90});
chassis.turnToPoint(-32,-36.5, 200);
chassis.moveToPoint(-32,-36.5, 400);
chassis.turnToPoint(-10,-36.5, 200);
  chassis.moveToPoint(-10, -35.5, 700, {true, 90});
    chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
}