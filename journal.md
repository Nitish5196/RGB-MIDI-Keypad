---
title: "RGB MIDI Keypad"
github: "[https://github.com/Nitish5196/Pocket-watch](https://github.com/Nitish5196/RGB-MIDI-Keypad)"
description: "A MIDI Keyboard with RGB led under each key and it has a rotary encoder , a display and 2 mechanical keys"
created_at: "2026-10-23"
total_time: "15"
---
## Oct 23 2026 - 5:20am - Oct 24 2026 12:10am: <schematic and PCB>

Hiii i downloaded the symbol and footprint needed from Kai Pereira's github page and started the schematic
### My idea is :
- to follow to guide
- add more keys to it 
- add individual leds under each key so they light up when pressed 
  researched wht part i would need and added the components to cart and updated the BOM in half life website and added it to the Readme too

<img width="793" height="491" alt="image" src="https://github.com/user-attachments/assets/14c5d8bb-1191-4bbe-8453-ac84fc70d06d" />

Next i added the symbols and connected them so now the schematic is done

<img width="813" height="547" alt="image" src="https://github.com/user-attachments/assets/875450c3-af88-418f-b86c-fa8abcb9c1bc" />

This took way longer than i expected , i had to look at the component's pin layout and added the symbols and connected it properly .since it has too many components it looks a bit messy 

**Total Time Spent :  5hrs**

## Oct 24 2026 - 3:00pm - Oct 25 2026 12:01am<schematic and PCB>

today i added the footprint and updated the PCB <img width="754" height="454" alt="image" src="https://github.com/user-attachments/assets/2bcbc5dc-15c4-4965-967f-059cdb5b5880" />
<img width="778" height="570" alt="image" src="https://github.com/user-attachments/assets/71d0eecc-ee84-4047-bb47-ed2e190495f1" />

Made my own footprint for they keys(ik it looks basic but i had 25 keys and i dont have time to customize all of them)

<img width="680" height="355" alt="image" src="https://github.com/user-attachments/assets/effc2bde-fedf-47fa-b184-daa53639517e" />
<img width="739" height="549" alt="image" src="https://github.com/user-attachments/assets/d81962da-d829-4a56-9b4d-3f9d0f79872e" />

Added the footprint
<img width="498" height="506" alt="image" src="https://github.com/user-attachments/assets/58cd2e40-d03f-4ec0-af28-df682c8df497" />

Now i need to arrange the components , add 3d model it and check if it fits and route everything 

**Total Time Spent :  3.5hrs**


## Oct 25 2026-9:12am  <gonna finish pcb>
<img width="702" height="491" alt="image" src="https://github.com/user-attachments/assets/bbd400f5-01fd-41b9-80ef-438d9e517f7a" />
<img width="632" height="429" alt="image" src="https://github.com/user-attachments/assets/ed2e2d4d-af19-4f57-bb23-a77cf6b959cf" />
<img width="473" height="342" alt="image" src="https://github.com/user-attachments/assets/a4ff6427-9a9f-4efe-97d3-450b2f47594f" />
<img width="543" height="442" alt="image" src="https://github.com/user-attachments/assets/8f21fd55-90fc-4754-8c4a-e61b3af4db1a" />

Im rearranging the components to ensure it looks good , its functional and tryin to keep the pcb as small as possible
So ye tht is the final version , i still need to route it and add the 3d part

**Total Time Spent :  2hrs**

## Oct 25 2026-12:00pm  <3d and routing >
I downloaded the 3d step for all the components from GrabCAD and added them , im having trouble aligning the PTA2043 <img width="657" height="461" alt="image" src="https://github.com/user-attachments/assets/ab267b6b-e943-4bf7-b74c-03f3624e2853" />

Now i added the 3d step file for it but idk how to make the copper exposed for keypad

<img width="660" height="588" alt="image" src="https://github.com/user-attachments/assets/2e4a194a-bfe1-4636-9180-709e11950f6e" />

Somehow got it to work , this took too long tht it shd just to align the PTA2043 and remove the mask i took 1.5hrs 💀 , so imma route everything as fast as possible .
### Since the reviewer is gonna think no one is dumb enough to take this long to do this imma start lapsing everything from now 

 ## BTW THE PCB IS DONE 
 <img width="587" height="519" alt="image" src="https://github.com/user-attachments/assets/fc77867f-f857-4d46-a1e0-6dd3a6dad2e7" />
<img width="646" height="567" alt="image" src="https://github.com/user-attachments/assets/ab23bccb-90fc-461e-8358-3c104e4f0ceb" />

I used 161 vias and the PCB still looks messy af

Here is the link - https://lapse.hackclub.com/timelapse/-awHgWNXWeuk - **1.5hrs** 

**Total Time:2.85hrs**

## Oct 25 2026 
added art to the PCB , exported gerber files and added BOM as csv and in readme tabular form . 
https://lapse.hackclub.com/timelapse/6ve3WGSaY_u2
https://lapse.hackclub.com/timelapse/IfFCZs6eKyKa
# Edited the Readme
so i decided to do the firmware durin build week cause its not optional rn ig , im happy with how the PCB turned out except for the ugly MPR121 (which i could have switched it to B.Cu , but then i would need a case for this to keep it safe and im lazy to go ahead like this ) 
[ i closed the tab before commiting the readme and got scared tht i lost everything thank god  github had a restore option]
![image](https://halflife.hackclub-assets.com/sessions/RXGGr7mRAaB2jnvurPIRsEWgx7vYT12E/ae670bcb9187d19fdc31cb64ebdfacb8d7760583f54d0cff86f8d86006927574.png)

![image](https://halflife.hackclub-assets.com/sessions/RXGGr7mRAaB2jnvurPIRsEWgx7vYT12E/20378251a88f23e20fa94f5c92547a8de202872dea6c8877fbc086273c14a12d.png)
**Total time:1.12**



