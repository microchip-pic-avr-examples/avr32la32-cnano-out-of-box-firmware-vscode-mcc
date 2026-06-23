<!-- Please do not change this logo with link -->

<a target="_blank" href="https://www.microchip.com/" id="top-of-page">
   <picture>
      <source media="(prefers-color-scheme: light)" srcset="images/mchp_logo_light.png" width="350">
      <source media="(prefers-color-scheme: dark)" srcset="images/mchp_logo_dark.png" width="350">
      <img alt="Microchip Technologies Inc." src="https://www.microchip.com/content/experience-fragments/mchp/en_us/site/header/master/_jcr_content/root/responsivegrid/header/logo.coreimg.100.300.png/1605828081463/microchip.png">
   </picture>
</a>

# Curiosity Nano Out-of-the-Box Code Using the AVR32LA32 Microcontroller With MCC Melody 

The AVR32LA32 Curiosity Nano Out-of-Box (OOB) code example features interactive demonstrations showcasing core device functionality – including GPIO control, capacitive touch, mechanical switch input, and UART communication. These demonstrations run automatically when the board is powered. 
The OOB firmware contains **two selectable programs**, each highlighting a key peripheral or feature set of the AVR32LA32 device. The system boots into **Program 1** by default, and users can switch between programs using simple character commands over UART.
- **Program 1:** Toggles LED blink frequency between 0.5 Hz and 2.5 Hz when either switch or touch button is pressed, with 0.5 Hz being the default frequency. 
- **Program 2:** Transmits the UART-based-8-bit incrementing counter upon a touch press for the duration of touch. When no touch is detected, the counter resets and a zero is transmitted. As a visual cue, the onboard LED is turned on while touch is active and turned off when no touch is detected.
 
Program switching is performed through the UART terminal by sending inputs 1 or 2. Any other input will display the program selection menu.  

**Note:** This project has been generated and developed using both Microsoft® Visual Studio Code and MPLAB® X IDE.    

## Related Documentation

- [AVR32LA32 Product page](https://www.microchip.com/en-us/product/avr32la32?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-LA&utm_content=avr32la32-cnano-out-of-box-firmware-vscode-mcc-github&utm_bu=MCU08)
- [AVR32LA32 Data sheet](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU08/ProductDocuments/DataSheets/AVR32LA14-20-28-32-DataSheet-DS40002684.pdf)
- [AVR32LA32 Examples on Microchip Discover](https://mplab-discover.microchip.com/v2?dsl=avr32la32)
- [AVR32LA32 Curiosity Nano User Guide](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU08/ProductDocuments/UserGuides/AVR32LA32-CNANO-UserGuide-DS50004120.pdf)
- [Getting Started with the AVR®LA Family](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU08/ApplicationNotes/ApplicationNotes/GettingStarted-AVR-LA-Family-DS.pdf)

## Software Used

- [MPLAB® Tools for Microsoft® Visual Studio Code (VS Code)](https://www.microchip.com/en-us/tools-resources/develop/mplab-tools-vs-code?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-LA&utm_content=avr32la32-cnano-out-of-box-firmware-vscode-mcc-github&utm_bu=MCU08) v1.2.5 or newer       
- [MPLAB® X IDE](https://www.microchip.com/en-us/tools-resources/develop/mplab-x-ide?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-LA&utm_content=avr32la32-cnano-out-of-box-firmware-vscode-mcc-github&utm_bu=MCU08) v6.30.0 or newer
- [MPLAB® XC8](https://www.microchip.com/en-us/tools-resources/develop/mplab-xc-compilers?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-LA&utm_content=avr32la32-cnano-out-of-box-firmware-vscode-mcc-github&utm_bu=MCU08) v3.10.0 or newer
- [MPLAB® Code Configurator (MCC)](https://www.microchip.com/en-us/tools-resources/configure/mplab-code-configurator?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-LA&utm_content=avr32la32-cnano-out-of-box-firmware-vscode-mcc-github&utm_bu=MCU08) v5.7.0 or newer 
- [MPLAB® Data Visualizer](https://www.microchip.com/en-us/tools-resources/debug/mplab-data-visualizer?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-LA&utm_content=avr32la32-cnano-out-of-box-firmware-vscode-mcc-github&utm_bu=MCU08)
- MCC Melody UART Driver version 1.10.3
- MCC Melody UART PLIB version 1.0.0
- MCC Melody RTC PLIB version 1.2.0
- MCC Melody TCB0 PLIB version 1.0.2
- MCC Melody Touch configurator Library version 4.5.0

## Hardware Used

- [AVR32LA32 Curiosity Nano Evaluation Kit](https://www.microchip.com/en-us/development-tool/ev24d63a?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-LA&utm_content=avr32la32-cnano-out-of-box-firmware-vscode-mcc-github&utm_bu=MCU08)

## Block Diagram

<p align="center">
  <img width=800 height=auto src="images/BlockDiagram.png">
  <br>Figure 1: Block Diagram<br>
</p>

## Demonstration Overview

**Program 1: LED Blink frequency Control via Switch and Touch Button**<br>
Program 1 allows real-time LED blink frequency adjustments between **0.5 Hz(default frequency)** and **2.5 Hz** using either the on-board capacitive touch button or the mechanical switch.This program executes automatically on power‑up.  

<p align="center">
  <img width=600 height=400 src="images/Program1_Demo_Gif.gif">
  <br>Figure 2: Program 1 Demonstration<br>
</p>

Users may switch from program 2 to program 1 by sending a <strong>1</strong> over the UART.

**Program 2: 8-bit Counter Transmission Over UART**<br>
Program 2 continously transmits an 8-bit counter value over the UART. The counter continuously increments as long as the touch button is pressed until it reaches to the maximum value. Once it reaches maximum the counter will not increment and stays the same value.The counter is reset to zero when the touch button is released. 

<p align="center">
  <img width=600 height=400 src="images/Program2_Demo_Gif.gif">
  <br>Figure 3: Program 2 Demonstration<br>
</p>
Users may switch from program 1 to program 2 by sending a <strong>2</strong> over the UART. 

Pressing any keys other than '1' and '2' will re-print the program selection menu while continuing to execute the current program. 

## Operation

Use the following steps to run the OOB firmware, to switch between programs and to interact with the device.
<ol>
<li><strong>Powering the Board</strong>
<ul>
<li> Connect the AVR32LA32 Curiosity Nano to your PC using a USB type-C cable. </li>
<li> The board automatically powers ON and executes Program 1.</li>
</ul>
</li>

<li><strong>Opening the UART Terminal</strong>
<ul>
<li> Refer to <a href = "https://github.com/microchip-pic-avr-examples/avr32la32-cnano-out-of-box-firmware-vscode-mcc#Using-MPLAB-Data-Visualizer"> Using MPLAB Data Visualizer</a> section for details on using the MPLAB Data Visualizer. </li>
</ul>
<p align="center">
  <img width="800" height="auto" src="images/defaultMenu.png">
  <br>Figure 4: Default Window<br>
</p>
</li>

<li>Interacting with Programs and Switching between them
    <div style="margin-left: 20px;">
      <p><em>Program 1:</em></p>
      <ul>
      <li> The on-board LED will be blinking with 0.5 Hz frequency by default. </li>
      <li> Tap the touch button or press the mechanical switch to alternate the LED blinking frequencies between 0.5 Hz and 2.5 Hz.</li>
      <li> Send a 2 over UART to switch to program 2 (8-bit counter transmission over UART).
      <li> The terminal displays - <br> <strong><em>Program changed: plotting ramp up graph<br>continuously press the touch button to display a ramp up graph.</em></strong><br> 
      <p align="center">
        <img width="auto" height="auto" src="images/Program2_Switching .png">
        <br>Figure 5: Switching to program 2<br>
      </p></li>   
      <li>Program 1 is currently running and if the user input is 1, then program 1 will continue to execute without any changes and the terminal displays -<br> <strong><em>Program 1 is active currently.</em></strong><br>
      <p align="center">
        <img width="auto" height="auto" src="images/Program1_ActiveCurrently.png">
        <br>Figure 6: Program 1 currently active<br>
      </p></li>
      </ul>
    </div>
    <div style="margin-left: 20px;">
      <p><em>Program 2:</em></p>
      <ul> 
      <li> Press the on-board touch button to send counter values over the UART. </li>
      <li> Press and hold the on-board touch button to generate a ramp sequence. </li>
      <li> Use a Time Plot in the Data Visualizer to view counter progression. Refer to the figure in Step 6 in <a href = "https://github.com/microchip-pic-avr-examples/avr32la32-cnano-out-of-box-firmware-vscode-mcc#Using-MPLAB-Data-Visualizer"> Using MPLAB Data Visualizer</a> section for the observed output. </li>
      <li> Send a 1 over the UART to switch to program 1 (LED blink frequency control via switch /touch button). </li>
      <li> The terminal displays - <br> <strong><em> Program changed: LED blinking <br> Press the switch or touch the button to change the LED's blinking interval.</em></strong><br>
      <p align="center">
        <img width="800" height="auto" src="images/Program1_Switching .png">
        <br>Figure 7: Switching to program 1<br>
      </p></li>
      <li> Program 2 is currently running, if the user input is 2, then program 2 will continue to execute without any changes and the terminal displays - <strong><em>Program 2 is active currently.</em></strong><br>
      <p align="center">
        <img width="auto" height="auto" src="images/Program2_ActiveCurrently.png">
        <br>Figure 8: Program 2 currently active<br>
      </p></li>
    </ul>
<ul>
<li>Any invalid key prints the menu again. </li>
<li> This data can be viewed in real time using the MPLAB Data Visualizer. <br> 
 <p align="center">
    <img width=auto height=auto src="images/Input_AnyKey.png">
    <br>Figure 9: Invaild Input, Program Selection window<br>
  </p>
</li>
</ul>
</li>
</ol>
<strong>Note:</strong> Close the terminal window to observe the ramp signal on the Time plot window, as it might print unknown characters on the terminal window, equivalent to the variable value.


## Using MPLAB Data Visualizer

<ol>
<li>Launch MPLAB Data Visualizer. <br>
<ul>
<li> In the MPLAB® X IDE, click the icon shown in the below image to launch MPLAB® Data Visualizer. 
<p align="center">
  <img width=750 height=auto src="images/DV_Icon.png">
  <br>Figure 10: Launching MPLAB Data Visualizer in MPLAB® X IDE <br>
</p>
</li>
<li> In the Microsoft® Visual Studio Code(VS Code) command palette, type <strong>>MPLAB: Data Visualizer </strong>, to launch MPLAB® Data Visualizer.
<p align="center">
  <img width=auto height=auto src="images/VSCODE_DV_Launch.png">
  <br>Figure 11: Launching MPLAB Data Visualizer in MPLAB® X IDE <br>
</p>
</li>
</ul>
<li> Select the COM port corresponding to the Curiosity Nano in the drop down menu of <strong>source</strong> field in the termainal window. 
<p align="center">
  <img width=800 height=auto src="images/DV_ComPort_Select.png">
  <br>Figure 12: selecting input source for the terminal <br>
</p>
</li>
<li> Set the baud rate to 115200 by clicking on the settings icon next to the COM port. </li>
<li> Click on the play icon to view the UART Communication on terminal window. 
<p align="center">
  <img width=auto height=auto src="images/DV_Baudrate.png">
  <br>Figure 13: Baud Rate Selection for terminal Window<br>
</p>
</li>
<li> The default message upon powering the board is displayed on the termainal. </li>
<li> Go to the Variable Streamer (located on the left side), Click on New. <br>
<p align="center">
  <img width=auto height=auto src="images/DV_VariableStreamer.png">
  <br>Figure 14: Variable Streamer Tab<br>
</p>
</li>
<li>  Add a variable as shown in the example configuration.
<ul>
  <li> Add Name for the variable streamer.
  <li> Select <strong>Framing mode</strong> as <strong>One’s Complement</strong>.
  <li> Type the <strong>Start of Frame</strong> value as <strong>0x03</strong>.
  <li>Add a new variable (Ramp_Counter).
</ul>
<p align="center">
  <img width=600 height=auto src="images/DV_VariableConfig.png">
  <br>Figure 15: Variable Configuration Window<br>
</p>
</li>
<li> Select the AVR32LA32 Curiosity Nano COM Port as the data source. Set the baud rate to 115200. <br>
</li>
<li> Click the Time Plot icon next to the variable to visualize the real-time data. <br>
<p align="center">
  <img width=800 height=auto src="images/VSCode_Graph.png">
  <br>Figure 16: Time Plot Window<br>
</p>
</li>
</ol>

## Perihperal Configuration

All peripheral configurations for this example are generated using the MPLAB® Code Configurator (MCC) for the AVR32LA32 microcontroller. The peripheral configuration is shown in the following table.
Refer to the [Software Used](https://github.com/microchip-pic-avr-examples/avr32la32-cnano-out-of-box-firmware-vscode-mcc#software-used) section to install the required tools.
Additional Links: [MCC Melody Technical Reference](https://onlinedocs.microchip.com/oxy/GUID-5A03F818-B7FC-4062-9792-57D08543B586-en-US-11/GUID-10A4FBC4-93BE-4328-89DF-48B768D60424.html)

|Sr. No.| Peripheral | Configuration | Usage |
|--|--|--|--|
| 1 | Clock Control |*CLKCTRL Settings:* <br> Clock Selection - Internal high-frequency oscillator <br>Prescaler Enable - Disable <br> Main Clock - 20 MHz <br>| System Clock |
| 2 | USART0 |**USART0**<br> *Configuration Settings:*<br> Requested Baudrate - 115200 <br>Parity - None <br> Data size - 8 bit <br> Stop bits - 1 <br> Redirect printf to UART - Enable <br><br> **UART0_Peripheral** <br> *Hardware Settings:* <br>Enable USART Transmitter - Enable <br> Enable USART Receiver - Enable <br> |Used for sending and receiving data from terminal |
| 3| TCB0 |*Hardware Settings:* <br> Enable Timer - Enable <br> Clock Selection - DIV1024 <br> Counter size - 16-bit<br>Timer Mode - INT <br> Timer Clock - 19531 Hz<br> Requested Timeout(s) - 1 <br><br> *Interrupt Settings:* <br> Generate ISR -Enable <br> Enable Capture or Timeout Interrupt - Enable| Used for LED blinking frequency control|
| 4 | RTC |*Hardware Settings:* <br> Enable RTC - Enable <br> Clock Select - Internal 32.768 kHz Oscillator <br> Prescaling Factor - RTC Clock/1 <br> RTC Clock - 32768 Hz<br><br>*Interrupt Settings:*<br>Overflow Interrupt Enable - Enable| Used by PTC peripheral|

<br><br>The following table details the pin configuration for the **Pins** peripheral in the Pins Window.

|Peripheral | Function | Pin Name | Pin Direction | Custom Name | Start High | Pull Up | Input/Sense Configuration|
|-----------|----------|----------|---------------|-------------|------------|---------|--------------------------|
| USART0 | TXD | PC1 | Output | IO_PC1 | Yes | No | Interrupt disabled |
| USART0 | RXD | PC2 | Input  | IO_PC2 | No  | No | Interrupt disabled |
|Touch   | ANx | PF3 | Input  | IO_PF3 | No  | No | Digital Input Buffer disabled |
| Pins   | GPIO| PC0 | In put | SW0    | No  | Yes| Sense falling edge |
| Pins   | GPIO| PF5 | Output | LED0   | No  | No | Interrupt disabled |

***Note:*** Lock the pins in the Pin Grid View of MCC, as mentioned in the above table prior to opening the **Pins** window. 

<br><br>To add the Touch library to the project, expand the libraries field in the device resources tab, click the add symbol present next to the Touch configurator to add the Touch library to the project. Now, configure the Touch library. <br>The following table details the Touch library configuration in the MCC.<br>

|Module | Configuration | Usage |
|-------|---------------|-------|
|Touch| *Create:* <br> Button - 1(click Add after selecting these) <br><br> *Configure*<br> Sensor pins: <br> Button 0 - Y35 (PF3)<br> Sensor Parameters: <br>*Button 0:* <br> Threshold - 100 <br> Hysteresis - 25 <br> PTC Clock - 2 MHz <br> Common Parameters: <br> ADC Prescaler - DIV10 <br> | To configure touch and generate API's for its Application |

<p align="center">
  <img width=auto height=auto src="images/MCC_TouchLibrary.png">
  <br>Figure 17: Adding Touch Library to the Project<br>
</p>

## Summary

The AVR32LA32 Curiosity Nano Out-of-Box Example offers a quick, interactive introduction to the AVR32LA32 device and its peripherals. This demonstration enables users to explore fundamental capabilities such as GPIO control, touch sensing, and UART communication through mechanical and capacitive inputs. It serves as an ideal starting point for new developers, showcasing the versatility and simplicity of the Curiosity Nano platform. 