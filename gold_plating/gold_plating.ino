//
// Arduino program for automating electroless gold plating process
//

bool DEBUG = false;

// Parameters for each vial
const float total_mass_per_vial[5] = {73.15, 90.43, 105.61, 85.26, 72.92};
const float num_samples_per_vial[5] = {2, 2, 2, 2, 2};
const float palladium_coordination_volume_factor[5] = {1.700, 2.393, 2.328, 2.616, 0.783};
const long palladium_coordination_minutes = 31;
const float palladium_reduction_volume_factor[5] = {1.035, 0.399, 0.946, 2.864, 2.380};
const long palladium_reduction_minutes = 96;
const float nickel_volume_factor[5] = {1, 1, 1, 1, 1};
const float nickel_reduction_volume_factor[5] = {1, 1, 1, 1, 1};
const float gold_volume_factor[5] = {2.596, 0.615, 0.988, 1.817, 1.629};

// Temperature measurement interval in milliseconds
const unsigned long temperature_measurement_interval = 60000;

// Stirrer speed
const int stirrer_speed = 52; // PWM value (0-255)

//
// Pin assignments
//

// Roller pumps
const int pump_in_amination = 22;              // Pump 1
const int pump_in_coordination_palladium = 24; // Pump 2
const int pump_in_reduction_palladium = 26;    // Pump 3
const int pump_in_nickel_plating_1 = 30;       // Pump 5
const int pump_in_nickel_plating_2 = 34;       // Pump 7
const int pump_in_gold_plating = 36;           // Pump 8
const int pump_in_water = 40;                  // Pump 10

// Roller pumps for draining (fast flow)
const int pump_out_1 = 38; // Pump 9
const int pump_out_2 = 32; // Pump 6
const int pump_out_3 = 28; // Pump 4
const int pump_out_4 = 42; // Pump 11
const int pump_out_5 = 44; // Pump 12

// Heater and stirrer
const int heater_toggle_switch = 11;
const int pin_heater = 12;
const int pin_stirrer = 13;

// Motor drivers
const int ENA1 = 25;
const int DIR1 = 27;
const int PUL1 = 29;
const int ENA2 = 31;
const int DIR2 = 33;
const int PUL2 = 35;

// Temperature sensor
const int pin_temperature_sensor = A2;

//
// Other constants
//

// Pulse width for stepper motor
const int motor_pulse_width = 500;

// Pump rate in mL/s
const float pump_rate = 0.2057;

// Distance between vials
const float X_interval = 30.0;
const float Y_interval = 38.0;

//
// Helper functions for calculating durations
//
unsigned long duration_amination_supply(float num_samples) { return (1000L * (float)num_samples * 1.0 / pump_rate); }

unsigned long duration_nickel_supply(float mass_mg)
{
    return (1000L * (1.0 / 1000.0 * 10.0 * mass_mg) / pump_rate);
}

unsigned long duration_gold_supply(float num_samples) { return (1000L * (float)num_samples * 2.0 / pump_rate); }

//
// Initial setup for pins
//
void setup()
{
    Serial.begin(9600);
    pinMode(pump_in_water, OUTPUT);
    pinMode(pump_out_1, OUTPUT);
    pinMode(pump_out_2, OUTPUT);
    pinMode(pump_out_3, OUTPUT);
    pinMode(pump_out_4, OUTPUT);
    pinMode(pump_out_5, OUTPUT);
    pinMode(pump_in_amination, OUTPUT);
    pinMode(pump_in_coordination_palladium, OUTPUT);
    pinMode(pump_in_reduction_palladium, OUTPUT);
    pinMode(pump_in_nickel_plating_1, OUTPUT);
    pinMode(pump_in_nickel_plating_2, OUTPUT);
    pinMode(pump_in_gold_plating, OUTPUT);
    pinMode(PUL1, OUTPUT);
    pinMode(DIR1, OUTPUT);
    pinMode(ENA1, OUTPUT);
    pinMode(PUL2, OUTPUT);
    pinMode(DIR2, OUTPUT);
    pinMode(ENA2, OUTPUT);
}

//
// Operation functions
//
void add_water_for_washing() // Washing involves adding water
{
    digitalWrite(pump_in_water, HIGH);
    delay(8000);
    digitalWrite(pump_in_water, LOW);
}

void drain_solution(int pump_pin, unsigned long delay_milliseconds)
{
    digitalWrite(pump_pin, HIGH);
    delay(delay_milliseconds);
    digitalWrite(pump_pin, LOW);
}

void drain_solution_all()
{
    unsigned long delay_milliseconds = 20000;
    drain_solution(pump_out_1, delay_milliseconds);
    drain_solution(pump_out_2, delay_milliseconds);
    drain_solution(pump_out_3, delay_milliseconds);
    drain_solution(pump_out_4, delay_milliseconds);
    drain_solution(pump_out_5, delay_milliseconds);
}

void move_stage(float distance, bool motor1)
{
    int dir = motor1 ? DIR1 : DIR2;
    int ena = motor1 ? ENA1 : ENA2;
    int pul = motor1 ? PUL1 : PUL2;
    int num_pulses = abs(distance) / 0.0099; // 0.0099 mm per pulse
    digitalWrite(ena, HIGH);
    delay(100);
    if (distance > 0)
    {
        digitalWrite(dir, LOW); // Decide whether to move right or left with HIGH and LOW
    }
    else
    {
        digitalWrite(dir, HIGH);
    }
    delay(100);

    for (int i = 0; i < num_pulses; i++) // Backward 5000 steps
    {
        digitalWrite(pul, HIGH);
        delayMicroseconds(motor_pulse_width);
        digitalWrite(pul, LOW);
        delayMicroseconds(motor_pulse_width);
    }
    delay(100);
    // digitalWrite(ena, LOW);
    delay(100);
}

void move_stage_y(float distance)
{
    move_stage(distance, false);
}

void move_stage_x(float distance)
{
    move_stage(distance, true);
}

void supply_and_move(int pump_pin, unsigned long duration_ms[], bool logging)
{
    bool move_x_axis[6] = {true, true, false, true, false, true};
    int direction[6] = {-1, -1, 1, 1, -1, 1};
    for (int i = 0; i < 5; i++)
    {
        supply_solution(pump_pin, duration_ms[i], logging);
        if (move_x_axis[i])
        {
            move_stage_x(direction[i] * X_interval);
        }
        else
        {
            move_stage_y(direction[i] * Y_interval);
        }
    }
    if (move_x_axis[5])
    {
        move_stage_x(direction[5] * X_interval);
    }
    else
    {
        move_stage_y(direction[5] * Y_interval);
    }
}

void repeat_washing_for_all_vials(unsigned long time_min, int times_washing)
{
    Serial.print("Washing: starting.");
    Serial.print(time_min);
    Serial.print(" minutes each, ");
    Serial.print(times_washing);
    Serial.println(" times");
    unsigned long durations_ms[5] = {8000, 8000, 8000, 8000, 8000};
    for (int i = 0; i < times_washing; i++)
    {
        Serial.print("Cycle ");
        Serial.print(i + 1);
        Serial.println("");
        supply_and_move(pump_in_water, durations_ms, false);
        delay(1000L * 60L * time_min);
        drain_solution_all();
    }
}

void fill_water()
{
    unsigned long durations_ms[5] = {8000, 8000, 8000, 8000, 8000};
    supply_and_move(pump_in_water, durations_ms, false);
}

void start_stirring()
{
    analogWrite(pin_stirrer, stirrer_speed); // Start stirring (Note: stirring also occurs during heating)
}

void stop_stirring()
{
    analogWrite(pin_stirrer, 0); // Stop stirring
}

void supply_solution(int pump_pin, unsigned long pump_duration, bool logging)
{
    if (pump_duration == 0)
    {
        digitalWrite(pump_pin, LOW);
        return;
    }
    if (logging)
    {
        Serial.print("Adding solution from pump ");
        Serial.print(pump_pin);
        Serial.print(", ");
        Serial.print(pump_duration);
        Serial.println(" ms");
    }
    digitalWrite(pump_pin, HIGH);
    delay(pump_duration);
    digitalWrite(pump_pin, LOW);
}

void read_and_display_temperature()
{
    int sensorValue = analogRead(pin_temperature_sensor);
    float voltage = sensorValue * (5.0 / 1023.0); // Convert to voltage
    float temperatureC = voltage * 100.0;         // Convert to Celsius (LM35 is 10 mV/°C)

    Serial.print(temperatureC);
    Serial.print(",");
    Serial.println(voltage);
}

void monitor_temperature_for_duration(unsigned long duration_minutes)
{
    long repeat_times = duration_minutes * 60000L / temperature_measurement_interval;

    for (int i = 0; i < repeat_times; i++)
    {
        read_and_display_temperature();
        delay(temperature_measurement_interval);
    }
}

void preheating_nickel_plating(int heater_output, unsigned long duration_minutes)
{
    analogWrite(pin_heater, heater_output); // Heating
    analogWrite(heater_toggle_switch, 255);
    delay(1000);
    toggle_heating();

    Serial.print("Heater output: ");
    Serial.println(heater_output);

    monitor_temperature_for_duration(duration_minutes);
}

void toggle_heating()
{
    analogWrite(heater_toggle_switch, 0);
    delay(300);
    analogWrite(heater_toggle_switch, 255);
}

void heating_gold_plating(int heater_output, unsigned long duration_minutes)
{
    // Set heating voltage
    analogWrite(pin_heater, heater_output); // Heating
    // Set to high and wait before toggling
    analogWrite(heater_toggle_switch, 255);
    delay(1000);
    // Start heating
    toggle_heating();
    analogWrite(pin_stirrer, stirrer_speed);
    Serial.print("Output to heater: ");
    Serial.println(heater_output);
    analogWrite(pin_heater, heater_output);

    monitor_temperature_for_duration(duration_minutes);
    Serial.println("Gold plating: Reaction finished. Draining solution.");
    drain_solution_all();

    // Stop heating
    toggle_heating();
}

void amination()
{
    Serial.println("Amination: Starting.");

    unsigned long durations_ms[5];
    for (int i = 0; i < 5; i++)
    {
        durations_ms[i] = duration_amination_supply(num_samples_per_vial[i]);
    }
    supply_and_move(pump_in_amination, durations_ms, true);
    delay(1000L * 60L * (DEBUG ? 1L : 60L));

    Serial.println("Amination: Reaction complete. Draining solution.");
    drain_solution_all();
    repeat_washing_for_all_vials(DEBUG ? 1L : 20L, DEBUG ? 1 : 3);
    Serial.println("Amination: Washing complete.");
}

void palladium_coordination()
{
    //
    // Palladium coordination
    //
    Serial.println("Palladium coordination: Starting.");
    unsigned long durations_ms[5];
    for (int i = 0; i < 5; i++)
    {
        durations_ms[i] = duration_nickel_supply(total_mass_per_vial[i] * palladium_coordination_volume_factor[i]);
    }
    supply_and_move(pump_in_coordination_palladium, durations_ms, true);
    delay(1000L * 60L * (DEBUG ? 1L : palladium_coordination_minutes));
    Serial.println("Palladium coordination: Reaction complete. Draining solution.");
    drain_solution_all();
    repeat_washing_for_all_vials(DEBUG ? 1L : 20L, DEBUG ? 1 : 3);
    Serial.println("Palladium coordination: Washing complete.");
}

//
// Reduction of palladium
//
void palladium_reduction()
{
    Serial.println("Reduction of palladium: Starting.");

    // Adding reduction agent
    unsigned long durations_ms[5];
    for (int i = 0; i < 5; i++)
    {
        durations_ms[i] = duration_nickel_supply(total_mass_per_vial[i] * palladium_reduction_volume_factor[i]);
    }
    supply_and_move(pump_in_reduction_palladium, durations_ms, true);
    delay(1000L * 60L * (DEBUG ? 1L : palladium_reduction_minutes));
    Serial.println("Reduction of palladium: Reaction complete. Draining solution.");

    // Draining solution
    drain_solution_all();

    // Washing
    repeat_washing_for_all_vials(DEBUG ? 1L : 20L, DEBUG ? 1 : 3);

    Serial.println("Reduction of palladium: Washing complete.");
}

//
// Nickel plating
//
void nickel_plating()
{
    Serial.println("Nickel plating: Starting.");

    // Adding nickel plating solution
    unsigned long durations_ms[5];
    for (int i = 0; i < 5; i++)
    {
        durations_ms[i] = duration_nickel_supply(total_mass_per_vial[i] * nickel_volume_factor[i]);
    }
    supply_and_move(pump_in_nickel_plating_1, durations_ms, true);

    // Preheating nickel plating
    Serial.println("Nickel plating: Preheating start.");
    preheating_nickel_plating(25, DEBUG ? 1L : 15L);

    // Adding reduction agent
    Serial.println("Nickel plating: Adding sodium hypophosphite solution");
    for (int i = 0; i < 5; i++)
    {
        durations_ms[i] = duration_nickel_supply(total_mass_per_vial[i] * nickel_reduction_volume_factor[i]);
    }
    supply_and_move(pump_in_nickel_plating_2, durations_ms, true);
    monitor_temperature_for_duration(DEBUG ? 1L : 120L);
    Serial.println("Nickel plating: Reaction finished. Draining solution.");
    drain_solution_all();

    // Stop heating
    toggle_heating();
    // Washing
    repeat_washing_for_all_vials(DEBUG ? 1L : 20L, DEBUG ? 1 : 3);

    Serial.println("Nickel plating: Washing complete.");
}

void gold_plating()
{
    //
    // Gold plating
    //
    Serial.println("Gold plating: Starting.");

    // Adding gold plating solution
    unsigned long durations_ms[5];
    for (int i = 0; i < 5; i++)
    {
        durations_ms[i] = duration_gold_supply(num_samples_per_vial[i] * gold_volume_factor[i]);
    }
    supply_and_move(pump_in_gold_plating, durations_ms, true);
    heating_gold_plating(18, DEBUG ? 1L : 120L);
    repeat_washing_for_all_vials(DEBUG ? 1L : 20L, DEBUG ? 1 : 3);
    Serial.println("Gold plating: Washing complete.");
}

void loop()
{
    analogWrite(pin_stirrer, 0); // Turn off stirring at the beginning

    // Wait for 10 seconds before starting.
    // This delay allows time to open the serial monitor after uploading the code.
    // Note that opening serial connection reboots the Arduino board.
    delay(10000L);

    Serial.println("Process started.");
    start_stirring();

    amination();
    palladium_coordination();
    palladium_reduction();
    nickel_plating();
    gold_plating();

    stop_stirring();
    fill_water();

    Serial.println("Process completed.");

    // Stop here: do not loop again
    while (true)
    {
    }
}
