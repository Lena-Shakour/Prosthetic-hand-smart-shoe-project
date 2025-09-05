
/*************************************************
 *                   Pin Config
 *************************************************/
#define NUM_SENSORS 4
#define FRONT 0
#define BACK 1
#define RIGHT 2
#define LEFT 3




/*************************************************
 *                   Calibiration
 *************************************************/
const unsigned long DOUBLE_PRESS_INTERVAL = 400; 
const int CALIB_SAMPLES = 100;
const int READ_SAMPLES = 20;
const int pin_switch = 15;

unsigned char close_task[] =  {5, 0b11111000, 20, 0b01111000, 0b11111000}; //movement length byte, torque,time,active motor, motor direction
unsigned char open_task[] =  {5, 0b11111000, 20, 0b01111000, 0b00000000}; //movement length byte, torque,time,active motor, motor direction
unsigned char spin_right[] =  {5, 0b11111000, 20, 0b10000000, 0b00000000}; //movement length byte, torque,time,active motor, motor direction 
unsigned char spin_left[] =  {5, 0b11111000, 20, 0b10000000, 0b10000000}; //movement length byte, torque,time,active motor, motor direction