# <h2> Electronics-Projects</h2>
<b>Projects based on Electronics Hardware and Software. Hardware used as Arduino R3, ARM LPC21xx.</b>
<h3>1. Air Quality Monitoring.</h3>
● Atmospheric Surrounding Air having Air Pollutants are measured using typical Gas Sensor MQ135 connected to Arduino R3. 
● The gas sensor continuously detects particulate matter, gases like CO2, SO2, NH3,etc. and sends values to the ADC of Arduino hardware, then hardware calculates using software formula code to display values in parts per million [ppm] as pollutant particle counts.
● More count means more pollution and Less count means clean air.
● We use Arduino Programming having continuous operation of Serial Communication for sending calculated values over webpage on computer using ESP8266 Wif8 module to Arduino, to show Remote Monitoring using Internet Of Things [IoT] concept.
● We use simple HTML coding for designing Webpage to display ppm values over WebBrowser.Als9 we display values on Arduino connected LCD Display and on Serial Monitor of Arduino IDE.

<h3>2. Design of Battery Management System.</h3>
● Typical Electronic Lithium Ion [Li] cell set forming a battery pack is used for maintaining high and low energy levels using ARM Risc hardware [32 Bit].
● We connect cells in series forming battery and use a Voltage divider to maintain cell voltages and currents at a desired range and discharge battery energy to 12Volt Electric Motor.
● We use Keil MicroVision IDE for ARM LPC214x Hardware Programming and set various values to continuously monitor and display current and voltage values of each cell and also total battery pack parameters. 
● Electric motor automatically starts when battery pack gets Fully charged [High] and stops when Fully discharged [Low].
● At Full discharge, Transistor as a Switch breaks load connection and connects to charger section of battery to begin charging. At Full charge, Transistor switch breaks charging section of battery to begin discharging to Load [Electric DC Motor] till low limit of cells parameters. This cycle continues using ARM controller.
● The Li Ion cells parameters are displayed in RealTime over LCD Display of ARM kit.
