# Smart-Home-Monitoring-System
An smart home system to monitoring environment in home with esp32 with multiplle sensors and real time date display on laptop and track conditions in hime by any local network.
 BILL METERIALS:
esp32 dev v1 (act like brain)
potentiometer  10k ( use to meansure the voltage from 0-4095 analog value)
PIR motion sensor (which detectes the motion )
led with 220ohm sensor ( when motion is detected the led glows)
DHT11 ( which is an small weathere station give the temp and humidity)
                                    THE WIRING PART :
 FOR DHT11 3 pin : VCC to 3.3V
                                  GND TO GND 
                                  DATA TO GPIO4
FOR PIR MOTION SENSOR : VCC TO  VIN (5V)
                                                   OUT TO GPIO27
                                                   GND TO GND
FOR POTENTIOMETER : VCC TO 3.3V
                                            GND TO GND
                                           DATA TO GPIO34
FOR LED : ANODE TO GPIO2
                  CATHODE TO RESISTOR TO GND
CODE : 
