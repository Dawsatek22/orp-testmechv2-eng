/*This is the code for the: orp_testmechv2 robot the version 2 version of orp testmechv1(link for v1 is here: https://github.com/Dawsatek22/orp-testmechv1-eng )
the code uses a Xbox one controller 
*/
#include <Bluepad32.h> // the library to use for bluetooth control.i recommend to learn how to use  it before starting with the projects
// link about bluepad32 library is here: https://bluepad32.readthedocs.io/en/latest/
#include <Wire.h> // the use the i2c functionality
#include <Adafruit_PWMServoDriver.h> // library  to use the servo driver. to install it more info here: http://learn.adafruit.com/adafruit-16-channel-pwm-slash-servo-shield
// below are the values mapped for the servos(MG96r for this project)
int minval = 300; // the min value of the servo.
int maxval = 575; // the max value for the servo.
int pulsval; // integer to map the values.
int servoval; // integer that maps the min and max values for the servos.
// below are the integers for the pwm pin to control the servo
int l1 = 0; // upper left joint frontside
int l2 = 1; // lower left joint backside
int l3 = 2; // upper left joint backside
int l4 = 3; // lower left joint backside
int r1 = 4; // upper right joint frontside
int r2 = 5; // lower right joint frontside
int r3 = 6; // lower right joint backside
int r4 = 7; // lower right joint backside
// below are the button integers to control the robot
int btn_A = 0x0001; // button a
int btn_B = 0x0002; // button b
int btn_X = 0x0000; // button x
int btn_Y = 0x0008; // button y
int btn_L = 0x0010; // Lb button
int btn_R = 0x0020; // RB button
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40); // calling the servo driver adress to use in the project with the default adress

ControllerPtr myControllers[BP32_MAX_GAMEPADS];
// below are the functions to move the servo left,right,forward,backwards
void calib() { // to calibrate the servo to a angle of 90
    // a button
pwm.setPWM(l1,90,servoval);
pwm.setPWM(l2,90,servoval);
pwm.setPWM(l3,90,servoval);
pwm.setPWM(l4,90,servoval);
pwm.setPWM(r1,90,servoval);
pwm.setPWM(r2,90,servoval);
pwm.setPWM(r3,90,servoval);
pwm.setPWM(r4,90,servoval);
Serial.print("servo calibrated");

}
void sweepright() { // to move the robot  rightwards
    // RB button
Serial.print("robot moves rightwards");
pwm.setPWM(l1,90,servoval);
pwm.setPWM(l2,0,servoval);
pwm.setPWM(l3,90,servoval);
pwm.setPWM(l4,0,servoval);
pwm.setPWM(r1,90,servoval);
pwm.setPWM(r2,0,servoval);
pwm.setPWM(r3,90,servoval);
pwm.setPWM(r4,0,servoval);
delay(500);
pwm.setPWM(l1,90,servoval);
pwm.setPWM(l2,90,servoval);
pwm.setPWM(l3,90,servoval);
pwm.setPWM(l4,90,servoval);
pwm.setPWM(r1,90,servoval);
pwm.setPWM(r2,90,servoval);
pwm.setPWM(r3,90,servoval);
pwm.setPWM(r4,90,servoval);     
}




void sweepleft() { // move the robot leftwards
    // LB button
Serial.print("robot moves leftwards");
pwm.setPWM(l1,90,servoval);
pwm.setPWM(l2,180,servoval);
pwm.setPWM(l3,90,servoval);
pwm.setPWM(l4,185,servoval);
pwm.setPWM(r1,90,servoval);
pwm.setPWM(r2,180,servoval);
pwm.setPWM(r3,90,servoval);
pwm.setPWM(r4,180,servoval);
delay(500);
pwm.setPWM(l1,90,servoval);
pwm.setPWM(l2,90,servoval);
pwm.setPWM(l3,90,servoval);
pwm.setPWM(l4,90,servoval);
pwm.setPWM(r1,90,servoval);
pwm.setPWM(r2,90,servoval);
pwm.setPWM(r3,90,servoval);
pwm.setPWM(r4,90,servoval);
}

void sweepback() { // moves the robot backwards
// b button
Serial.println("sweep backwards" );
pwm.setPWM(l1,120,servoval);
pwm.setPWM(l3,120,servoval);
pwm.setPWM(r1,60,servoval);
pwm.setPWM(r3,60,servoval);
pwm.setPWM(l2,90,servoval);
pwm.setPWM(l4,90,servoval);
pwm.setPWM(r2,90,servoval);
pwm.setPWM(r4,90,servoval);
delay(500);
pwm.setPWM(l1,90,servoval);
pwm.setPWM(l2,90,servoval);
pwm.setPWM(l3,90,servoval);
pwm.setPWM(l4,90,servoval);
pwm.setPWM(r1,90,servoval);
pwm.setPWM(r2,90,servoval);
pwm.setPWM(r3,90,servoval);
pwm.setPWM(r4,90,servoval);
}
void sweepforward() { // moves the robot forwards
// y button
Serial.println("going_forward");
pwm.setPWM(r1,160,servoval);
pwm.setPWM(r3,160,servoval);
pwm.setPWM(l1,20,servoval);
pwm.setPWM(l3,20,servoval);
pwm.setPWM(l2,90,servoval);
pwm.setPWM(l4,90,servoval);
pwm.setPWM(r2,90,servoval);
pwm.setPWM(r4,90,servoval);
delay(500);
pwm.setPWM(r1,90,servoval);
pwm.setPWM(r3,90,servoval);
pwm.setPWM(l1,90,servoval);
pwm.setPWM(l3,90,servoval);
pwm.setPWM(l2,90,servoval);
pwm.setPWM(l4,90,servoval);
pwm.setPWM(r2,90,servoval);
pwm.setPWM(r4,90,servoval);
}

// This callback gets called any time a new gamepad is connected.
// Up to 4 gamepads can be connected at the same time.
void onConnectedController(ControllerPtr ctl) {
    bool foundEmptySlot = false;
    for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
        if (myControllers[i] == nullptr) {
            Serial.printf("CALLBACK: Controller is connected, index=%d\n", i);
            // Additionally, you can get certain gamepad properties like:
            // Model, VID, PID, BTAddr, flags, etc.
            ControllerProperties properties = ctl->getProperties();
            Serial.printf("Controller model: %s, VID=0x%04x, PID=0x%04x\n", ctl->getModelName().c_str(), properties.vendor_id,
                           properties.product_id);
            myControllers[i] = ctl;
            foundEmptySlot = true;
            break;
        }
    }
    if (!foundEmptySlot) {
        Serial.println("CALLBACK: Controller connected, but could not found empty slot");
    }
}

void onDisconnectedController(ControllerPtr ctl) {
    bool foundController = false;

    for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
        if (myControllers[i] == ctl) {
            Serial.printf("CALLBACK: Controller disconnected from index=%d\n", i);
            myControllers[i] = nullptr;
            foundController = true;
            break;
        }
    }

    if (!foundController) {
        Serial.println("CALLBACK: Controller disconnected, but not found in myControllers");
    }
}

void dumpGamepad(ControllerPtr ctl) {
    Serial.printf(
        "idx=%d, dpad: 0x%02x, buttons: 0x%04x, axis L: %4d, %4d, axis R: %4d, %4d, brake: %4d, throttle: %4d, "
        "misc: 0x%02x, gyro x:%6d y:%6d z:%6d, accel x:%6d y:%6d z:%6d\n",
        ctl->index(),        // Controller Index
        ctl->dpad(),         // D-pad
        ctl->buttons(),      // bitmask of pressed buttons
        ctl->axisX(),        // (-511 - 512) left X Axis
        ctl->axisY(),        // (-511 - 512) left Y axis
        ctl->axisRX(),       // (-511 - 512) right X axis
        ctl->axisRY(),       // (-511 - 512) right Y axis
        ctl->brake(),        // (0 - 1023): brake button
        ctl->throttle(),     // (0 - 1023): throttle (AKA gas) button
        ctl->miscButtons(),  // bitmask of pressed "misc" buttons
        ctl->gyroX(),        // Gyro X
        ctl->gyroY(),        // Gyro Y
        ctl->gyroZ(),        // Gyro Z
        ctl->accelX(),       // Accelerometer X
        ctl->accelY(),       // Accelerometer Y
        ctl->accelZ()        // Accelerometer Z
    );
}



   



void processGamepad(ControllerPtr ctl) {
    // There are different ways to query whether a button is pressed.
    // By query each button individually:
    //  a(), b(), x(), y(), l1(), etc...


// below are the button commands for  the robot
    if (ctl->buttons() == btn_A ) {
  calib();
    }

    if (ctl->buttons() == btn_B ) {       
sweepback();
delay(500);
sweepback();
    }
    if (ctl->buttons() == btn_L) {
sweepleft();
delay(500);
sweepleft();

   

    }

    if (ctl->buttons() == btn_R ) {
   sweepright();
delay(500);
sweepright();



    }

if (ctl->y()) {
sweepforward();
delay(500);
sweepforward();

}
    // Another way to query controller data is by getting the buttons() function.
    // See how the different "dump*" functions dump the Controller info.
    dumpGamepad(ctl);
}







void processControllers() {
    for (auto myController : myControllers) {
       if (myController && myController->isConnected() && myController->hasData()) {
            if (myController->isGamepad()) {
                processGamepad(myController);
           
            } else {
                Serial.println("Unsupported controller");
            }
       }
    }

}
// Arduino setup function. Runs in CPU 1
void setup() { // below are the setup for the robot
   
    Serial.begin(115200);
    Serial.printf("Firmware: %s\n", BP32.firmwareVersion());
    const uint8_t* addr = BP32.localBdAddress();
    Serial.printf("BD Addr: %2X:%2X:%2X:%2X:%2X:%2X\n", addr[0], addr[1], addr[2], addr[3], addr[4], addr[5]);

    // Setup the Bluepad32 callbacks
    BP32.setup(&onConnectedController, &onDisconnectedController);

    // "forgetBluetoothKeys()" should be called when the user performs
    // a "device factory reset", or similar.
    // Calling "forgetBluetoothKeys" in setup() just as an example.
    // Forgetting Bluetooth keys prevents "paired" gamepads to reconnect.
    // But it might also fix some connection / re-connection issues.
    BP32.forgetBluetoothKeys();

    // Enables mouse / touchpad support for gamepads that support them.
    // When enabled, controllers like DualSense and DualShock4 generate two connected devices:
    // - First one: the gamepad
    // - Second one, which is a "virtual device", is a mouse.
    // By default, it is disabled.
    BP32.enableVirtualDevice(false);
    // below are the setup for the servo driver
    servoval = map(pulsval,0,180,minval,maxval); // maps the servo values
    pwm.begin();
    pwm.setOscillatorFrequency(27000000);
    pwm.setPWMFreq(50);  // This is the maximum PWM frequency
}

// Arduino loop function. Runs in CPU 1.
void loop() {
    // This call fetches all the controllers' data.
    // Call this function in your main loop.
    bool dataUpdated = BP32.update();
    if (dataUpdated)
        processControllers();

    // The main loop must have some kind of "yield to lower priority task" event.
    // Otherwise, the watchdog will get triggered.
    // If your main loop doesn't have one, just add a simple `vTaskDelay(1)`.
    // Detailed info here:
    // https://stackoverflow.com/questions/66278271/task-watchdog-got-triggered-the-tasks-did-not-reset-the-watchdog-in-time

    //     vTaskDelay(1);
    delay(150);
}
