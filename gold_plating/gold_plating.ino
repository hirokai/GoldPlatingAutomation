<<<<<<< HEAD
bool DEBUG = false;
float X_idou = 30.0;
float Y_idou = 38.0;

long ondo_sokutei_kankaku = 60000;

int pump_in_sennjou = 40;           // Pump 10
int pump_out_1 = 38;                // Pump 9
int pump_out_2 = 32;                // Pump 6
int pump_out_3 = 28;                // Pump 4
int pump_out_4 = 42;                // Pump 11
int pump_out_5 = 44;                // Pump 12
int pump_in_aminoka = 22;           // Pump 1
int pump_in_paraziumuhaii = 24;     // Pump 2
int pump_in_paraziumukanngenn = 26; // Pump 3;
int pump_in_nikkerumekki_1 = 30;    // Pump 5
int pump_in_nikkerumekki_2 = 34;    // Pump 7
int pump_in_kinnmekki = 36;         // Pump 8

int kanetu_suitti = 11;
int kanetu = 12;
int kakuhann = 13;

int kanetu_yomitori = A2;

int ENA1 = 25; // define Enable Pin
int DIR1 = 27; // define Direction pin
int PUL1 = 29; // define Pulse pin

int ENA2 = 31;
int DIR2 = 33;
int PUL2 = 35;

// int motor_pulse_haba = 1000; // 固定
int motor_pulse_haba = 500; // 固定

float pump_sokudo = 0.2057;

float omosa = 250;
int kosuu = 5;
int zikann_aminoka_in = (int)(1000 * (float)kosuu * 1.0 / pump_sokudo);
int zikann_palladium_in = (int)(1000 * (1.0 / 1000.0 * 10.0 * omosa) / pump_sokudo);        // 0.2はポンプが1秒間に出すことが出来る溶液の量
int zikann_palladium_kangen_in = (int)(1000 * (1.0 / 1000.0 * 10.0 * omosa) / pump_sokudo); // 0.2はポンプが1秒間に出すことが出来る溶液の量
int zikann_nikkeru_in1 = (int)(1000 * (1.0 / 1000.0 * 10.0 * omosa) / pump_sokudo);         // 0.2はポンプが1秒間に出すことが出来る溶液の量
int zikann_nikkeru_in2 = (int)(1000 * (1.0 / 1000.0 * 10.0 * omosa) / pump_sokudo);         // 0.2はポンプが1秒間に出すことが出来る溶液の量
int zikann_kinnmekki_in = (int)(1000 * (float)kosuu * 2.0 / pump_sokudo);

void setup()
{
    Serial.begin(9600);
    pinMode(pump_in_sennjou, OUTPUT);
=======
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
const int pump_out_1 = 38;                     // Pump 9
const int pump_out_2 = 32;                     // Pump 6
const int pump_out_3 = 28;                     // Pump 4
const int pump_out_4 = 42;                     // Pump 11
const int pump_out_5 = 44;                     // Pump 12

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
>>>>>>> fa9b790 (Initial commit: Refactored code from 2025.11.03 run.)
    pinMode(pump_out_1, OUTPUT);
    pinMode(pump_out_2, OUTPUT);
    pinMode(pump_out_3, OUTPUT);
    pinMode(pump_out_4, OUTPUT);
    pinMode(pump_out_5, OUTPUT);
<<<<<<< HEAD
    pinMode(pump_in_aminoka, OUTPUT);
    pinMode(pump_in_paraziumuhaii, OUTPUT);
    pinMode(pump_in_paraziumukanngenn, OUTPUT);
    pinMode(pump_in_nikkerumekki_1, OUTPUT);
    pinMode(pump_in_nikkerumekki_2, OUTPUT);
    pinMode(pump_in_kinnmekki, OUTPUT);
=======
    pinMode(pump_in_amination, OUTPUT);
    pinMode(pump_in_coordination_palladium, OUTPUT);
    pinMode(pump_in_reduction_palladium, OUTPUT);
    pinMode(pump_in_nickel_plating_1, OUTPUT);
    pinMode(pump_in_nickel_plating_2, OUTPUT);
    pinMode(pump_in_gold_plating, OUTPUT);
>>>>>>> fa9b790 (Initial commit: Refactored code from 2025.11.03 run.)
    pinMode(PUL1, OUTPUT);
    pinMode(DIR1, OUTPUT);
    pinMode(ENA1, OUTPUT);
    pinMode(PUL2, OUTPUT);
    pinMode(DIR2, OUTPUT);
    pinMode(ENA2, OUTPUT);
<<<<<<< HEAD
    // put your setup code here, to run once
    analogWrite(kakuhann, 0); // 攪拌止めておく
}

// 以下のパラメータは、変更したら名前を付けて保存を行う
float list_omosa[5] = {73.15, 90.43, 105.61, 85.26, 72.92};
float list_kosuu[5] = {2, 2, 2, 2, 2};
float palladium_coordination_volume_factor[5] = {1.700, 2.393, 2.328, 2.616, 0.783};
long palladium_coordination_minutes = 31;
float palladium_reduction_volume_factor[5] = {1.035, 0.399, 0.946, 2.864, 2.380};
long palladium_reduction_minutes = 96;
float nickel_volume_factor[5] = {1, 1, 1, 1, 1};
float nickel_kangen_volume_factor[5] = {1, 1, 1, 1, 1};
float gold_volume_factor[5] = {2.596, 0.615, 0.988, 1.817, 1.629};

unsigned long aminoka_keisann(float kosuu) { return (1000L * (float)kosuu * 1.0 / pump_sokudo); }

unsigned long nikkeru_keisann(float omosa)
{
    return (1000L * (1.0 / 1000.0 * 10.0 * omosa) / pump_sokudo);
}

unsigned long kinnmekki_keisann(float kosuu) { return (1000L * (float)kosuu * 2.0 / pump_sokudo); }

void youekisuteru(int pump_pin, unsigned long delay_nagasa)
{
    digitalWrite(pump_pin, HIGH);
    delay(delay_nagasa);
    digitalWrite(pump_pin, LOW);
}

void youeki_suteru_all()
{
    youekisuteru(pump_out_1, 20000);
    youekisuteru(pump_out_2, 20000); // 45,47動くけど逆向き
    youekisuteru(pump_out_3, 20000); // 43,49完全に動かない
    youekisuteru(pump_out_4, 20000);
    youekisuteru(pump_out_5, 20000);
}

void youeki_suteru_all2()
{
    digitalWrite(pump_out_1, HIGH);
    digitalWrite(pump_out_2, HIGH);
    digitalWrite(pump_out_3, HIGH);
    digitalWrite(pump_out_4, HIGH);
    digitalWrite(pump_out_5, HIGH);
    delay(20000L);
    digitalWrite(pump_out_1, LOW);
    digitalWrite(pump_out_2, LOW);
    digitalWrite(pump_out_3, LOW);
    digitalWrite(pump_out_4, LOW);
    digitalWrite(pump_out_5, LOW);

    // youekisuteru(pump_out_2, 20000);//45,47動くけど逆向き
    // youekisuteru(pump_out_3, 20000);//43,49完全に動かない
}

void idou_shinagara_senjou_kurikaesu(unsigned long time_min, int kaisuu)
{
    Serial.print("洗浄開始: ");
    Serial.print(time_min);
    Serial.print("分ずつ, ");
    Serial.print(kaisuu);
    Serial.println("回");
    for (int i = 0; i < kaisuu; i++)
    {
        Serial.print(i + 1);
        Serial.println("回目");
        sennjou();
        stage_idou_x(-X_idou);
        sennjou();
        stage_idou_x(-X_idou);
        sennjou();
        stage_idou_y(Y_idou);
        sennjou();
        stage_idou_x(X_idou);
        sennjou();
        stage_idou_y(-Y_idou);
        stage_idou_x(X_idou);
        delay(1000L * 60L * time_min);
        youeki_suteru_all();
    }
}

void mizuireteoku()
{
    sennjou();
    stage_idou_x(-X_idou);
    sennjou();
    stage_idou_x(-X_idou);
    sennjou();
    stage_idou_y(Y_idou);
    sennjou();
    stage_idou_x(X_idou);
    sennjou();
    stage_idou_y(-Y_idou);
    stage_idou_x(X_idou);
}

void kakuhannkaisi()
{
    analogWrite(kakuhann, 52); // 攪拌の開始　加熱の所にも攪拌があるので注意
}

void kakuhannsyuuryou()
{
    analogWrite(kakuhann, 0); // 攪拌の開始　加熱の所にも攪拌があるので注意
}

void youeki_ireru(int pump_pin, unsigned long pump_zikan)
{
    Serial.print("溶液入れる: ピン");
    Serial.print(pump_pin);
    Serial.print(", ");
    Serial.print(pump_zikan);
    Serial.println(" ms");
    digitalWrite(pump_pin, HIGH);
    delay(pump_zikan);
    digitalWrite(pump_pin, LOW);
}

void nikkerumekki_yonetu(int outvoltage, int jikan_hun1)
{
    analogWrite(kanetu, outvoltage); // 加熱
    analogWrite(kanetu_suitti, 255);
    delay(1000);
    analogWrite(kanetu_suitti, 0);
    delay(300);
    analogWrite(kanetu_suitti, 255);

    int sensorPin = kanetu_yomitori;
    Serial.println(outvoltage);

    long repeat_times1 = jikan_hun1 * 60000L / ondo_sokutei_kankaku;

    for (int i = 0; i < repeat_times1; i++)
    {
        int sensorValue = analogRead(sensorPin);      // アナログ値読み取り
        float voltage = sensorValue * (5.0 / 1023.0); // 電圧に変換
        float temperatureC = voltage * 100.0;
        Serial.print(temperatureC);
        Serial.print(",");
        Serial.println(voltage);
        delay(ondo_sokutei_kankaku);
    }
}

void nikkerumekki_kanetu(int outvoltage, unsigned long jikan_hun2)
{
    long repeat_times2 = jikan_hun2 * 60000L / ondo_sokutei_kankaku; // 60000L / 10000L;

    for (long i = 0; i < repeat_times2; i++)
    {
        int sensorValue = analogRead(kanetu_yomitori); // アナログ値読み取り
        float voltage = sensorValue * (5.0 / 1023.0);  // 電圧に変換
        float temperatureC = voltage * 100.0;          // 摂氏に変換（LM35は10mV/℃）

        Serial.print(temperatureC);
        Serial.print(",");
        Serial.println(voltage);
        delay(ondo_sokutei_kankaku);
    }
    Serial.println("ニッケルめっき: 反応終了。溶液捨てる。");
    youeki_suteru_all();
    analogWrite(kanetu_suitti, 0);
    delay(300);
    analogWrite(kanetu_suitti, 255);
}

void sennjou() // 洗浄は水を入れる動作をする
{
    // Serial.println("水を入れます");
    digitalWrite(pump_in_sennjou, HIGH);
    delay(8000);
    digitalWrite(pump_in_sennjou, LOW);
    // Serial.println("水を入れました");
}

void kinnmekki_kanetu(int outvoltage, unsigned long jikan_hun)
{

    analogWrite(kanetu, outvoltage); // 加熱
    analogWrite(kanetu_suitti, 255);
    delay(1000);
    analogWrite(kanetu_suitti, 0);
    delay(300);
    analogWrite(kanetu_suitti, 255);
    analogWrite(kakuhann, 52);
    // put your setup code here, to run once:
    int sensorPin = kanetu_yomitori;
    Serial.println(outvoltage);
    analogWrite(kanetu, outvoltage);

    long repeat_times2 = jikan_hun * 60000L / ondo_sokutei_kankaku;
    for (long i = 0; i < repeat_times2; i++)
    {
        int sensorValue = analogRead(sensorPin);      // アナログ値読み取り
        float voltage = sensorValue * (5.0 / 1023.0); // 電圧に変換
        float temperatureC = voltage * 100.0;         // 摂氏に変換（LM35は10mV/℃）

        Serial.print(temperatureC);
        Serial.print(",");
        Serial.println(voltage);
        delay(ondo_sokutei_kankaku);
    }
    Serial.println("金めっき: 反応終了。溶液捨てる。");
    youeki_suteru_all();
    analogWrite(kanetu_suitti, 0);
    delay(300);
    analogWrite(kanetu_suitti, 255);
}

void stage_idou(float kyori, bool motor1)
=======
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
>>>>>>> fa9b790 (Initial commit: Refactored code from 2025.11.03 run.)
{
    int dir = motor1 ? DIR1 : DIR2;
    int ena = motor1 ? ENA1 : ENA2;
    int pul = motor1 ? PUL1 : PUL2;
<<<<<<< HEAD
    int kaisuu = abs(kyori) / 0.0099; // mm単位で表す5cm動かしたい場合は50mmとかく今回は3cmなので30mmとする
    digitalWrite(ena, HIGH);
    delay(100);
    if (kyori > 0)
    {
        digitalWrite(dir, LOW); // 右に動くか左に動くかをHIGHとIOWで決める
        // Serial.println("dir: LOW");
=======
    int num_pulses = abs(distance) / 0.0099; // 0.0099 mm per pulse
    digitalWrite(ena, HIGH);
    delay(100);
    if (distance > 0)
    {
        digitalWrite(dir, LOW); // Decide whether to move right or left with HIGH and LOW
>>>>>>> fa9b790 (Initial commit: Refactored code from 2025.11.03 run.)
    }
    else
    {
        digitalWrite(dir, HIGH);
<<<<<<< HEAD
        // Serial.println("dir: HIGH");
    }
    delay(100);

    for (int i = 0; i < kaisuu; i++) // Backward 5000 steps
    {
        digitalWrite(pul, HIGH);
        delayMicroseconds(motor_pulse_haba);
        digitalWrite(pul, LOW);
        delayMicroseconds(motor_pulse_haba);
=======
    }
    delay(100);

    for (int i = 0; i < num_pulses; i++) // Backward 5000 steps
    {
        digitalWrite(pul, HIGH);
        delayMicroseconds(motor_pulse_width);
        digitalWrite(pul, LOW);
        delayMicroseconds(motor_pulse_width);
>>>>>>> fa9b790 (Initial commit: Refactored code from 2025.11.03 run.)
    }
    delay(100);
    // digitalWrite(ena, LOW);
    delay(100);
}

<<<<<<< HEAD
void stage_idou_y(float kyori)
{
    // Serial.print("stage_idou_y: ");
    // Serial.println(kyori);
    stage_idou(kyori, false);
}
void stage_idou_x(float kyori)
{
    // Serial.print("stage_idou_x: ");
    // Serial.println(kyori);
    stage_idou(kyori, true);
}

void stage_test()
{
    delay(3000);
    Serial.println("開始");
    stage_idou_x(-X_idou);
    delay(1000);
    stage_idou_x(-X_idou);
    delay(1000);
    stage_idou_y(Y_idou);
    delay(1000);
    stage_idou_x(X_idou);
    delay(1000);
    stage_idou_y(-Y_idou);
    stage_idou_x(X_idou);
    delay(1000);
=======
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
>>>>>>> fa9b790 (Initial commit: Refactored code from 2025.11.03 run.)
}

void loop()
{
<<<<<<< HEAD

    delay(10000L);
    kakuhannkaisi();

    Serial.println("アミノ化開始");
    youeki_ireru(pump_in_aminoka, aminoka_keisann(list_kosuu[0]));
    stage_idou_x(-X_idou); // 下側に移動する
    youeki_ireru(pump_in_aminoka, aminoka_keisann(list_kosuu[1]));
    stage_idou_x(-X_idou);
    youeki_ireru(pump_in_aminoka, aminoka_keisann(list_kosuu[2]));
    stage_idou_y(Y_idou); // 右側に移動するものが置いてある側
    youeki_ireru(pump_in_aminoka, aminoka_keisann(list_kosuu[3]));
    stage_idou_x(X_idou);
    youeki_ireru(pump_in_aminoka, aminoka_keisann(list_kosuu[4]));
    stage_idou_y(-Y_idou);
    stage_idou_x(X_idou);
    delay(1000L * 60L * (DEBUG ? 1L : 60L));

    Serial.println("アミノ化: 反応終了。溶液捨てる。");
    youeki_suteru_all();
    idou_shinagara_senjou_kurikaesu(DEBUG ? 1L : 20L, DEBUG ? 1 : 3);
    Serial.println("アミノ化: 洗浄終了");

    //
    // パラジウム配位
    //
    long jikan = 0;
    Serial.println("パラジウム配位: 開始");
    youeki_ireru(pump_in_paraziumuhaii, nikkeru_keisann(list_omosa[0] * palladium_coordination_volume_factor[0]));
    stage_idou_x(-X_idou);
    youeki_ireru(pump_in_paraziumuhaii, nikkeru_keisann(list_omosa[1] * palladium_coordination_volume_factor[1]));
    stage_idou_x(-X_idou);
    youeki_ireru(pump_in_paraziumuhaii, nikkeru_keisann(list_omosa[2] * palladium_coordination_volume_factor[2]));
    stage_idou_y(Y_idou);
    youeki_ireru(pump_in_paraziumuhaii, nikkeru_keisann(list_omosa[3]) * palladium_coordination_volume_factor[3]);
    stage_idou_x(X_idou);
    youeki_ireru(pump_in_paraziumuhaii, nikkeru_keisann(list_omosa[4]) * palladium_coordination_volume_factor[4]);
    stage_idou_y(-Y_idou);
    stage_idou_x(X_idou);
    delay(1000L * 60L * (DEBUG ? 1L : palladium_coordination_minutes));
    Serial.println("パラジウム配位: 反応終了。溶液捨てる。");
    youeki_suteru_all();
    idou_shinagara_senjou_kurikaesu(DEBUG ? 1L : 20L, DEBUG ? 1 : 3);
    Serial.println("パラジウム配位: 洗浄終了。");

    //
    // パラジウム還元
    //
    Serial.println("パラジウム還元: 開始");
    youeki_ireru(pump_in_paraziumukanngenn, nikkeru_keisann(list_omosa[0]) * palladium_reduction_volume_factor[0]);
    stage_idou_x(-X_idou);
    youeki_ireru(pump_in_paraziumukanngenn, nikkeru_keisann(list_omosa[1]) * palladium_reduction_volume_factor[1]);
    stage_idou_x(-X_idou);
    youeki_ireru(pump_in_paraziumukanngenn, nikkeru_keisann(list_omosa[2]) * palladium_reduction_volume_factor[2]);
    stage_idou_y(Y_idou);
    youeki_ireru(pump_in_paraziumukanngenn, nikkeru_keisann(list_omosa[3]) * palladium_reduction_volume_factor[3]);
    stage_idou_x(X_idou);
    youeki_ireru(pump_in_paraziumukanngenn, nikkeru_keisann(list_omosa[4]) * palladium_reduction_volume_factor[4]);
    stage_idou_y(-Y_idou);
    stage_idou_x(X_idou);
    delay(1000L * 60L * (DEBUG ? 1L : palladium_reduction_minutes));
    Serial.println("パラジウム還元: 反応終了。溶液捨てる。");
    youeki_suteru_all();
    idou_shinagara_senjou_kurikaesu(DEBUG ? 1L : 20L, DEBUG ? 1 : 3);
    Serial.println("パラジウム還元: 洗浄終了。");

    //
    // ニッケルめっき
    // 条件を振って
    //
    Serial.println("ニッケルめっき: 開始");
    youeki_ireru(pump_in_nikkerumekki_1, nikkeru_keisann(list_omosa[0]) * nickel_volume_factor[0]);
    stage_idou_x(-X_idou);
    youeki_ireru(pump_in_nikkerumekki_1, nikkeru_keisann(list_omosa[1]) * nickel_volume_factor[1]);
    stage_idou_x(-X_idou);
    youeki_ireru(pump_in_nikkerumekki_1, nikkeru_keisann(list_omosa[2]) * nickel_volume_factor[2]);
    stage_idou_y(Y_idou);
    youeki_ireru(pump_in_nikkerumekki_1, nikkeru_keisann(list_omosa[3]) * nickel_volume_factor[3]);
    stage_idou_x(X_idou);
    youeki_ireru(pump_in_nikkerumekki_1, nikkeru_keisann(list_omosa[4]) * nickel_volume_factor[4]);
    stage_idou_y(-Y_idou);
    stage_idou_x(X_idou);
    // ニッケルめっきの予熱
    Serial.println("ニッケルめっき: 予熱開始");
    nikkerumekki_yonetu(25, DEBUG ? 1L : 15L);
    //
    Serial.println("ニッケルめっき: ホスフィン酸ナトリウム水溶液 入れる");
    youeki_ireru(pump_in_nikkerumekki_2, nikkeru_keisann(list_omosa[0]) * nickel_kangen_volume_factor[0]);
    stage_idou_x(-X_idou);
    youeki_ireru(pump_in_nikkerumekki_2, nikkeru_keisann(list_omosa[1]) * nickel_kangen_volume_factor[1]);
    stage_idou_x(-X_idou);
    youeki_ireru(pump_in_nikkerumekki_2, nikkeru_keisann(list_omosa[2]) * nickel_kangen_volume_factor[2]);
    stage_idou_y(Y_idou);
    youeki_ireru(pump_in_nikkerumekki_2, nikkeru_keisann(list_omosa[3]) * nickel_kangen_volume_factor[3]);
    stage_idou_x(X_idou);
    youeki_ireru(pump_in_nikkerumekki_2, nikkeru_keisann(list_omosa[4]) * nickel_kangen_volume_factor[4]);
    stage_idou_y(-Y_idou);
    stage_idou_x(X_idou);
    nikkerumekki_kanetu(25, DEBUG ? 1L : 120L);
    idou_shinagara_senjou_kurikaesu(DEBUG ? 1L : 20L, DEBUG ? 1 : 3);
    Serial.println("ニッケルめっき: 洗浄終了");

    //
    // 金めっき
    //

    Serial.println("金めっき: 反応開始");
    youeki_ireru(pump_in_kinnmekki, kinnmekki_keisann(list_kosuu[0]) * gold_volume_factor[0]);
    stage_idou_x(-X_idou);
    youeki_ireru(pump_in_kinnmekki, kinnmekki_keisann(list_kosuu[1]) * gold_volume_factor[1]);
    stage_idou_x(-X_idou);
    youeki_ireru(pump_in_kinnmekki, kinnmekki_keisann(list_kosuu[2]) * gold_volume_factor[2]);
    stage_idou_y(Y_idou);
    youeki_ireru(pump_in_kinnmekki, kinnmekki_keisann(list_kosuu[3]) * gold_volume_factor[3]);
    stage_idou_x(X_idou);
    youeki_ireru(pump_in_kinnmekki, kinnmekki_keisann(list_kosuu[4]) * gold_volume_factor[4]);
    stage_idou_y(-Y_idou);
    stage_idou_x(X_idou);
    kinnmekki_kanetu(18, DEBUG ? 1L : 120L);
    idou_shinagara_senjou_kurikaesu(DEBUG ? 1L : 20L, DEBUG ? 1 : 3);
    kakuhannsyuuryou();
    Serial.println("金めっき: 洗浄終了");
    mizuireteoku();

    Serial.println("終了しました。");

    // 終了後に繰り返さないようにする
=======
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
>>>>>>> fa9b790 (Initial commit: Refactored code from 2025.11.03 run.)
    while (true)
    {
    }
}
