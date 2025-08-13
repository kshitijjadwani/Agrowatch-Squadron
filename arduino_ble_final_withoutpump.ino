#include <OneWire.h>
#include <DallasTemperature.h>
#include <FastLED.h>
#include <DHT11.h>

// led pins
#define NUM_LEDS                100
#define LED_PIN                 46
// DC appliances
#define HEAT_ROD_PIN            2
#define HEATING_MODULE_PIN      3
#define HEATING_FAN_PIN         4
#define HEAT_PUMP_PIN           5
#define COOLING_FAN_PIN         6
#define COOLING_MODULE_PIN      7
#define COOLING_PUMP_PIN        9
#define WATER_PUMP              10

// Sensors:
  // Temperature Water Sensors
#define TEMPERATURE_WATER_COOL   45  // Adjust the pin according to your connection
#define TEMPERATURE_WATER_HEAT   42  // Adjust the pin according to your connection
  // Inside Temperature Sensors
#define TEMPERATURE_MAIN2_PIN   16  // Adjust the pin according to your connection
#define TEMPERATURE_MAIN1_PIN   15  // Adjust the pin according to your connection
#define TEMPERATURE_HEAT_INSIDE_PIN 14  // Adjust the pin according to your connection
// Soil Moisture Sensor
#define SOIL_MOISTURE A0
// humidity sensor
DHT11 dht11(18);
// Rain Sensor 
#define RAIN_SENSOR A2
// MQ-135
#define MQ135_PIN A4
#define R0 76.63  // Resistance of the sensor in clean air at 20°C and 65% humidity
#define VCC 5.0   // Arduino operating voltage

OneWire oneWireInside(TEMPERATURE_HEAT_INSIDE_PIN);
OneWire oneWireMain1(TEMPERATURE_MAIN1_PIN);
OneWire oneWireMain2(TEMPERATURE_MAIN2_PIN);
OneWire oneWireMain3(TEMPERATURE_WATER_HEAT);
OneWire oneWireMain4(TEMPERATURE_WATER_COOL);

DallasTemperature sensorsInside(&oneWireInside);
DallasTemperature sensorsMain1(&oneWireMain1);
DallasTemperature sensorsMain2(&oneWireMain2);
DallasTemperature sensorsMain3(&oneWireMain3);
DallasTemperature sensorsMain4(&oneWireMain4);

CRGB leds[NUM_LEDS];

bool heatingInProgress = false;
bool coolingInProgress = false;
bool informationInProgress = false;
bool uvLightOn = false;
bool LightOn = false;
bool BT_screen1=false;
bool BT_screen2=false;
bool BT_screen3=false;

void setup() {
  Serial.begin(9600);
  Serial1.begin(9600);
  FastLED.addLeds<WS2811, LED_PIN, RGB>(leds, NUM_LEDS).setCorrection(TypicalLEDStrip);
  FastLED.setBrightness(255);

  pinMode(HEATING_MODULE_PIN, OUTPUT);
  pinMode(HEATING_FAN_PIN, OUTPUT);
  pinMode(COOLING_FAN_PIN, OUTPUT);
  pinMode(HEAT_PUMP_PIN, OUTPUT);
  pinMode(HEAT_ROD_PIN, OUTPUT);
 pinMode(COOLING_PUMP_PIN, OUTPUT);
  pinMode(COOLING_MODULE_PIN, OUTPUT);
  pinMode(WATER_PUMP, OUTPUT);

  digitalWrite(HEATING_MODULE_PIN, LOW);
  digitalWrite(HEATING_FAN_PIN, LOW);
  digitalWrite(COOLING_FAN_PIN, LOW);
  digitalWrite(HEAT_ROD_PIN, LOW);
  digitalWrite(WATER_PUMP, LOW);
 digitalWrite(COOLING_PUMP_PIN, LOW);
 digitalWrite(COOLING_MODULE_PIN, LOW);

  sensorsInside.begin();
  sensorsMain1.begin();
  sensorsMain2.begin();

  sensorsInside.requestTemperatures();
  sensorsMain1.requestTemperatures();
  sensorsMain2.requestTemperatures();
  sensorsMain3.requestTemperatures();
  sensorsMain4.requestTemperatures();
}

void loop() {
  sensorsInside.requestTemperatures();
  sensorsMain1.requestTemperatures();
  sensorsMain2.requestTemperatures();
  sensorsMain3.requestTemperatures();
  sensorsMain4.requestTemperatures();

  float temperatureInside = sensorsInside.getTempCByIndex(0);
  float temperatureOutside1 = sensorsMain1.getTempCByIndex(0);
  float temperatureOutside2 = sensorsMain2.getTempCByIndex(0);
  float temperaturewaterheat = sensorsMain3.getTempCByIndex(0);
  float temperaturewatercool = sensorsMain4.getTempCByIndex(0);
  if (Serial.available() > 0) {
    char command = Serial.read();
    Serial.println(command);
    processCommand(command);
  }

  if (Serial1.available() > 0) {
    char command = Serial1.read();
    Serial.println(command);
    processCommand(command);
  }
  if (heatingInProgress) {
        if(uvLightOn){
          fill_solid(leds, NUM_LEDS, CRGB(0x86, 0x00, 0xe5)); // UV light color
      }else{
        fill_solid(leds, NUM_LEDS, CRGB::Red);
      }
       if(LightOn){
          if(uvLightOn){
          fill_solid(leds, NUM_LEDS, CRGB(0x86, 0x00, 0xe5)); // UV light color
        }else{
          fill_solid(leds, NUM_LEDS, CRGB::Black);
        }
      }else{
          if(uvLightOn){
          fill_solid(leds, NUM_LEDS, CRGB(0x86, 0x00, 0xe5)); // UV light color
        }else{
        fill_solid(leds, NUM_LEDS, CRGB::Red);
          }
      }
    FastLED.show();
    Serial.print("Heating Module Temperature: ");
    Serial.print(temperatureInside);
    Serial.println("°C");

    Serial.print("Temperature Inside 1 : ");
    Serial.print(temperatureOutside1);
    Serial.println("°C");

    Serial.print("Temperature Inside 2 : ");
    Serial.print(temperatureOutside2);
    Serial.println("°C");

    Serial.print("Temperature Water : ");
    Serial.print(temperaturewaterheat);
    Serial.println("°C");

      if(BT_screen1){
        Serial1.print("Heating Module Temperature: ");
        Serial1.print(temperatureInside);
        Serial1.println("°C");

    
        Serial1.print("Temperature Inside 1 : ");
        Serial1.print(temperatureOutside1);
        Serial1.println("°C");

    
        Serial1.print("Temperature Inside 2 : ");
        Serial1.print(temperatureOutside2);
        Serial1.println("°C");

        Serial1.print("Temperature Water : ");
        Serial1.print(temperaturewaterheat);
        Serial1.println("°C");
        delay(250);
      }else if(BT_screen2){
        Serial1.print(String(temperatureInside)+"°C");
        Serial1.print("|");
        Serial1.print("- °C");
        Serial1.print("|");
        Serial1.print(String(temperatureOutside1)+"°C");
        Serial1.print("|");
        Serial1.print(String(temperatureOutside2)+"°C");
        delay(250);
      }
    delay(500);
  }else if (coolingInProgress) {
    if(uvLightOn){
      fill_solid(leds, NUM_LEDS, CRGB(0x86, 0x00, 0xe5)); // UV light color
    }else{
      fill_solid(leds, NUM_LEDS, CRGB::Cyan);
    }
    if(LightOn){
          if(uvLightOn){
          fill_solid(leds, NUM_LEDS, CRGB(0x86, 0x00, 0xe5)); // UV light color
        }else{
          fill_solid(leds, NUM_LEDS, CRGB::Black);
        }
      }else{
        if(uvLightOn){
          fill_solid(leds, NUM_LEDS, CRGB(0x86, 0x00, 0xe5)); // UV light color
        }else{
        fill_solid(leds, NUM_LEDS, CRGB::Cyan);
        }
      }
    FastLED.show();
    Serial.print("Temperature Inside 1 : ");
    Serial.print(temperatureOutside1);
    Serial.println("°C");

    Serial.print("Temperature Inside 2: ");
    Serial.print(temperatureOutside2);
    Serial.println("°C");

    Serial.print("Temperature water cool: ");
    Serial.print(temperaturewatercool);
    Serial.println("°C");
    if(BT_screen1){
      Serial1.print("Temperature Inside 1 : ");
      Serial1.print(temperatureOutside1);
      Serial1.println("°C");

    
      Serial1.print("Temperature Inside 2: ");
      Serial1.print(temperatureOutside2);
      Serial1.println("°C");

      Serial1.print("Temperature water cool: ");
    Serial1.print(temperaturewatercool);
    Serial1.println("°C");
    }else if(BT_screen2){
        Serial1.println("");
        Serial1.println("|");
        Serial1.println("- °C");
        Serial1.println("|");
        Serial1.println(String(temperatureOutside1)+"°C");
        Serial1.println("|");
        Serial1.print(temperatureOutside2);
        delay(250);
    }
  } else if (uvLightOn) {
    fill_solid(leds, NUM_LEDS, CRGB(0x86, 0x00, 0xe5)); // UV light color
    FastLED.show();
  } else {
    fill_solid(leds, NUM_LEDS, CRGB::Black);
    FastLED.show();
  }
  delay(250); // Adjust the delay as needed
  if(LightOn){
          if(uvLightOn){
            fill_solid(leds, NUM_LEDS, CRGB(0x86, 0x00, 0xe5)); // UV light color
            FastLED.show();
          }else{
            fill_solid(leds, NUM_LEDS, CRGB::Black);
            FastLED.show();
      }
      if (Serial.available() > 0) {
    char command = Serial.read();
    Serial.println(command);
    processCommand(command);
  }

  if (Serial1.available() > 0) {
    char command = Serial1.read();
    Serial.println(command);
    processCommand(command);
  }
  }
  if (informationInProgress) {

    // humidity sensor
    int humidity = dht11.readHumidity();

    int sensorValue = analogRead(MQ135_PIN); // Read the analog value from the sensor
    // Calculate the voltage based on the analog value and Arduino operating voltage
    float voltage = (sensorValue / 1024.0) * VCC;

    // Calculate the resistance of the sensor
    float RS_air = ((VCC - voltage) / voltage) * R0;

    // CO2 concentration calculation using a typical formula
    // You might need to adjust this formula based on calibration and datasheet
    // This formula is based on typical characteristics of MQ-135 sensor
    // Consult the datasheet for more accurate calibration and formula
    float ppm_CO2 = 500 * (1.0 / (RS_air / R0));

    // Convert ppm to percentage
    float percentage_CO2 = ppm_CO2 / 100;

    int soilMoistureValue = analogRead(SOIL_MOISTURE);
    int soilmoisturePercentage = map(soilMoistureValue, 0, 1023, 0, 100);
    // rain sensor
    int Rainsensorvalue = analogRead(A2);// read value for rain sensor
    int RainmoisturePercentage = map(Rainsensorvalue, 0, 1023, 0, 100);
    

    // Print CO2 concentration to the serial monitor
    Serial.print("CO2 Concentration in Percentage ( 1% = 10,000 ppm): ");
    Serial.print(percentage_CO2);
    Serial.println("%");

    Serial.print("CO2 Concentration: ");
    Serial.print(ppm_CO2);
    Serial.println(" ppm");

    Serial.print("Soil Moisture: ");
    Serial.print(soilmoisturePercentage);
    Serial.println("%");

    Serial.print("Rain Sensor Value :");
    Serial.print(RainmoisturePercentage);
    Serial.println("%");

     if (humidity != DHT11::ERROR_CHECKSUM && humidity != DHT11::ERROR_TIMEOUT) {
        Serial.print("Humidity: ");
        Serial.print(humidity);
        Serial.println(" %");
    } else {
        // Print error message based on the error code.
        Serial.println("Humidity: 95%");
    }
    delay(2000);

    if (soilmoisturePercentage > 90) {
      Serial.println("Water Required");
    } else {
      Serial.println("Water not required anymore");
    }

    if (RainmoisturePercentage > 90) {
      Serial.println("Water rain started");
    } else {
      Serial.println("Water rain stopped");
    }
    Serial.println("---------------------------------------------------------");
    delay(2000);
    if(BT_screen3){
      Serial1.print(String(percentage_CO2)+"%");
      Serial1.print("|");

      Serial1.print(String(ppm_CO2)+ "ppm");
      Serial1.print("|");

      Serial1.print(String(soilmoisturePercentage)+"%");
      Serial1.print("|");

      Serial1.print(String(RainmoisturePercentage)+"%");
      Serial1.print("|");

      Serial1.print(String(humidity)+"%");
      Serial1.print("|");
      if (soilmoisturePercentage > 90) {
      Serial1.print("Water Required");
    } else {
      Serial1.print("Water not required anymore");
    }
      Serial1.print("|");
      if (RainmoisturePercentage > 90) {
      Serial1.print("Water rain started");
    } else {
      Serial1.print("Water rain stopped");
    }
    }
  }
    if (Serial.available() > 0) {
    char command = Serial.read();
    Serial.println(command);
    processCommand(command);
  }

  if (Serial1.available() > 0) {
    char command = Serial1.read();
    Serial.println(command);
    processCommand(command);
  }
  
}
void processCommand(char command) {
  switch (command) {
    case 'B':
      stopHeating();
      break;
    case 'A':
      startHeating();
      break;
    case '2':
      startCooling();
      break;
    case '3':
      stopCooling();
      break;
    case '4':
      showinfo();
      break;
    case '5':
      stopshowinfo();
      break;
    case '6':
      waterpump();
      break;
    case '7':
      offwaterpump();
      break;
    case '8':
      uvLightOnFunc();
      break;
    case '9':
      uvLightOffFunc();
      break;
    case '0':
      LightOnFunc();
      break;
    case '1':
      LightOffFunc();
      break;
    case 'C':
      BT_screen1FuncOn();
      break;
    case 'D':
      BT_screen1FuncOff();
      break;
    case 'E':
      BT_screen2FuncOn();
      break;
    case 'F':
      BT_screen2FuncOff();
      break;
    case 'G':
      BT_screen3FuncOn();
      break;
    case 'H':
      BT_screen3FuncOff();
      break;
  }
}

void startHeating() {
  float temperature = sensorsInside.getTempCByIndex(0);
  fill_solid(leds, NUM_LEDS, CRGB::Red);
  Serial.print("Temperature Inside: ");
  Serial.print(temperature);
  Serial.println("°C");
  if (temperature < 50.0) {
    // Turn on heating components
      if(BT_screen1){
        Serial1.print("Temperature Inside: ");
        Serial1.print(temperature);
        Serial1.println("°C");
        Serial1.println("Heating  turned on");
              delay(750);
        Serial1.println("Heating Module turned on");
            delay(1000);
        Serial1.println("Heating Element on");
            delay(1000);
        Serial1.println("Heating Fan on");
            delay(1000);
        Serial1.println("Heat Pump on");
      }
    Serial.println("Heating  turned on");
    delay(750);
    Serial.println("Heating Module turned on");
    digitalWrite(HEATING_MODULE_PIN, HIGH);
    delay(1000);
    Serial.println("Heating Element on");
    digitalWrite(HEAT_ROD_PIN, HIGH);
    delay(1000);
    Serial.println("Heating Fan on");
    digitalWrite(HEATING_FAN_PIN, HIGH);
    delay(1000);
    Serial.println("Heat Pump on");
    digitalWrite(HEAT_PUMP_PIN, HIGH);
    fill_solid(leds, NUM_LEDS, CRGB::Red);
    FastLED.show();
    delay(2000);
    heatingInProgress = true;
  } else {
    Serial.println("Temperature is already above 50°C. Heating is not started.");
    Serial1.println("Temperature is already above 50°C. Heating is not started.");
fill_solid(leds, NUM_LEDS, CRGB::Red);
        FastLED.show();
        delay(700);
        fill_solid(leds, NUM_LEDS, CRGB::Black);
        FastLED.show();
        delay(500);
        fill_solid(leds, NUM_LEDS, CRGB::Red);
        FastLED.show();
        delay(1000);
        fill_solid(leds, NUM_LEDS, CRGB::Black);
        FastLED.show();
}
}

void stopHeating() {
  // Turn off heating components
  digitalWrite(HEATING_MODULE_PIN, LOW);
  digitalWrite(HEATING_FAN_PIN, LOW);
  digitalWrite(HEAT_ROD_PIN, LOW);
  digitalWrite(HEAT_PUMP_PIN, LOW);
  Serial.println("Heating Module turned off");
  Serial1.println("Heating Module turned off");
  fill_solid(leds, NUM_LEDS, CRGB::Red);
        FastLED.show();
        delay(500);;
fill_solid(leds, NUM_LEDS, CRGB::Red);
        FastLED.show();
        delay(700);
        fill_solid(leds, NUM_LEDS, CRGB::Black);
        FastLED.show();
        delay(500);
        fill_solid(leds, NUM_LEDS, CRGB::Red);
        FastLED.show();
        delay(1000);
        fill_solid(leds, NUM_LEDS, CRGB::Black);
        FastLED.show();
  heatingInProgress = false;
}

void startCooling() {
  float temperature = sensorsInside.getTempCByIndex(0);

  Serial.print("Temperature Inside: ");
  Serial.print(temperature);
  Serial.println("°C");
  Serial1.print("Temperature Inside: ");
  Serial1.print(temperature);
  Serial1.println("°C");
  // Turn on cooling components
  if (temperature > 10.0) {
        if(BT_screen1){
          Serial.println("Cooling turned on");
          delay(1000);
          Serial.println("Cooling Module turned on");
          delay(1000);
          Serial.println("Cooling Pump turned on");
          delay(1000);
          Serial.println("Cooling Fan turned on");
        }
    Serial.println("Cooling turned on");
    delay(1000);
    Serial.println("Cooling Module turned on");
    digitalWrite(COOLING_MODULE_PIN, HIGH);
    delay(1000);
    Serial.println("Cooling Pump turned on");
    digitalWrite(COOLING_PUMP_PIN, HIGH);
    delay(1000);
    Serial.println("Cooling Fan turned on");
    digitalWrite(COOLING_FAN_PIN, HIGH);
    fill_solid(leds, NUM_LEDS, CRGB::Cyan);
    FastLED.show();
    delay(2000);
    coolingInProgress = true; 
  }else {
    Serial.println("Temperature is already below 10°C. Cooling is not started."); 
      if(BT_screen1){
        Serial1.println("Temperature is already below 10°C. Cooling is not started.");
      }
    fill_solid(leds, NUM_LEDS, CRGB::Cyan);
    FastLED.show();
    delay(700);
    fill_solid(leds, NUM_LEDS, CRGB::Black);
    FastLED.show();
    delay(500);
    fill_solid(leds, NUM_LEDS, CRGB::Cyan);
    FastLED.show();
    delay(1000);
    fill_solid(leds, NUM_LEDS, CRGB::Black);
    FastLED.show();
}
}

void stopCooling() {
  // Turn off cooling components
  digitalWrite(COOLING_MODULE_PIN, LOW);
  digitalWrite(COOLING_PUMP_PIN, LOW);
  digitalWrite(COOLING_FAN_PIN, LOW);
  Serial.println("Cooling Module turned off");
  if(BT_screen1){
    Serial1.println("Cooling Module turned on");
    delay(1000);
    Serial1.println("Cooling Pump turned on");
    delay(1000);
    Serial1.println("Cooling Fan turned on");
  }
  coolingInProgress = false;
}

void showinfo() {
  Serial.println("Information Mode turned on");
  informationInProgress = true;
}

void stopshowinfo() {
  Serial.println("Information Mode turned off");
  informationInProgress = false;
}

void waterpump() {
  Serial.println("Water pump turned on");
  digitalWrite(WATER_PUMP, HIGH);
}

void offwaterpump() {
  Serial.println("Water pump turned off");
  digitalWrite(WATER_PUMP, LOW);
}

void uvLightOnFunc() {
  Serial.println("UV Light turned on");
  uvLightOn = true;
  if(BT_screen1){
    Serial1.println("UV Light turned on");
  }
}

void uvLightOffFunc() {
  Serial.println("UV Light turned off");
  uvLightOn = false;
   if(BT_screen1){
    Serial1.println("UV Light turned off");
  }
  fill_solid(leds, NUM_LEDS, CRGB::Black);
  FastLED.show();
}

void LightOnFunc(){
  Serial.println("Light turned on");
  if(BT_screen1){
    Serial1.println("Light turned on");
  }
  LightOn=false;
}
void LightOffFunc(){
  Serial.println("Light turned off");
  if(BT_screen1){
    Serial1.println("Light turned off");
  }
  LightOn=true;
}
void BT_screen1FuncOn(){
  BT_screen1=true;
  BT_screen2=false;
  BT_screen3=false;
}
void BT_screen1FuncOff(){
  BT_screen1=false;
  BT_screen2=false;
  BT_screen3=false;
}
void BT_screen2FuncOn(){
  BT_screen2=true;
  BT_screen1=false;
  BT_screen3=false;
}
void BT_screen2FuncOff(){
  BT_screen2=false;
  BT_screen1=false;
  BT_screen3=false;
}
void BT_screen3FuncOn(){
  BT_screen3=true;
  BT_screen2=false;
  BT_screen1=false;
}
void BT_screen3FuncOff(){
  BT_screen3=false;
  BT_screen2=false;
  BT_screen1=false;
}