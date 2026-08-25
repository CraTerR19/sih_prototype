#include <DHT.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <time.h>
#include <vector>

#define DHTPIN 27
#define DHTTYPE DHT11
#define MPIN 34
DHT dht(DHTPIN, DHTTYPE);

// String ssid = "";
// String password = "";
const char* ssid = "Team10";
const char* password = "passwordkyahai";
String writeAPIKey = "";
std::vector<float> numbers1;
std::vector<float> numbers2;
std::vector<float> numbers3;

// std::vector<int> times;

 int STATE = 0; 

class off{
  public:
  void Values(){



//add those temps and humid values
  float offTemp = dht.readTemperature();  
  numbers1.push_back(offTemp);
  float offHumid = dht.readHumidity();
  numbers2.push_back(offHumid); 
   float offMoist = analogRead(MPIN);
  numbers3.push_back(offMoist);  
//  times.push_back(currentTime);

  }
  
};
  //define class n obj
off myValues;
void setup() {
  Serial.begin(9600);
  dht.begin();

 
  


//   Serial.print("Enter Your Wifi Name: ");
// //wait the code and stop it here untill you get a user input
//   while(Serial.available() == 0){
//     delay(10);
//   }
//   //Basically read the string input untill \n (new line or enter) is tapped
// ssid = Serial.readStringUntil('\n');

//  Serial.print("Enter Your Wifi Password: ");
// //wait the code and stop it here untill you get a user input
//   while(Serial.available() == 0){
//     delay(10);
//   }
//   //Basically read the string input untill \n (new line or enter) is tapped
// password = Serial.readStringUntil('\n');


//ssid.c_str(), password.c_str() this means ki take the address of all the char of the string..we could have initialized them as char* at first but we had to take the input also as a string.. sooo..yeah
  // WiFi.begin(ssid.c_str(), password.c_str());
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    
  }
  Serial.println("\nWiFi connected!");
  // configTime(19800, 0, "pool.ntp.org");

 
}

void loop() {
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();
  float moisture = analogRead(MPIN);
  Serial.print(moisture);



  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read DHT11");
  } else if (WiFi.status() == WL_CONNECTED) {
     
    HTTPClient http;
    String url = "https://api.thingspeak.com/update?api_key=D306RTF1ZHWC12NM";
    url += "&field1=" + String(temperature);
    url += "&field2=" + String(humidity);
    url += "&field3=" + String(moisture);

    if(STATE == 1){
for(int k = 0; k<numbers1.size(); k++){
  Serial.println("\nWiFi Reconnected!");
    HTTPClient http;
    String url = "https://api.thingspeak.com/update?api_key=D306RTF1ZHWC12NM";
        url += "&field1=" + String(temperature);
    url += "&field2=" + String(humidity);

    //IMPORTANT!!!!!!! multiply time by 10000 and the (last 4 digits)/100 are temp, same with humidity
     url += "&field4=" + String(numbers1[k]);
     url += "&field6=" + String(numbers3[k]);
    url += "&field5=" + String(numbers2[k]);
    //  url += "&field7=" + String(times[k]);
    http.begin(url);
    int responseCode = http.GET();
    http.end();
    delay(15000);
  }
    }
    http.begin(url);
    int responseCode = http.GET();
    Serial.print("Response: ");
    Serial.println(responseCode);
    if(STATE ==1){
      Serial.println();
     Serial.print("Temp values collected Offline: ");
      for (int i = 0; i < numbers1.size(); i++) {
     Serial.println();
     Serial.print(numbers1[i]);
     
      }
     
     Serial.println();
Serial.println();
      Serial.print("humid values collected Offline: ");
      for (int j = 0; j < numbers2.size(); j++) {
     Serial.println();
     Serial.print(numbers2[j]);
     
      }
       Serial.println();
Serial.println();
      Serial.print("Moisture values collected Offline: ");
      for (int l = 0; l < numbers3.size(); l++) {
     Serial.println();
     Serial.print(numbers3[l]);
     
      }
      Serial.println();
      Serial.println();
      numbers1.clear();
      numbers2.clear();
      numbers3.clear();
      // times.clear();


      STATE = 0;
    }

    http.end();
  } else if(WiFi.status() != WL_CONNECTED){
    myValues.Values();
    STATE = 1;
    Serial.print("Reconnecting...");
    WiFi.begin(ssid, password);
     
}

  

  delay(15000); // ThingSpeak minimum interval
}


//OR JUST DO int date = year * 10000 + month * 100 + day;
//then add the tempOffline to it and send it