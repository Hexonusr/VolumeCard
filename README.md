# VolumeCard
VolumeCard is a small DIY project to control your system's sound volume via your Arduino board.

## Quick start

### Arduino connection 
Requirements:
- Arduino board;
- Potentiometr;
- Any Linux distro;
- pactl package;
 
 ### Quik start
 1. Connect your Arduino Board;
 
 2. Wire potentiometer.

    NOTE: potentiometer input port by default is A0. To change it change the very fist line of `VolumeCard.ino` file: 
    ```ino
    #define VAL A0       //Defines input source for volume regulator
    ```
 3. Upload sketch to the Arduino;
 4. Open project folder in terminal;
 5. Make `volume_control.sh` file executable:
    ```bash
    chmod +x volume_control.sh
    ```
 6. Run script:
    ```bash
    volume_control.sh
    ```
    OR
    ```bash
    volume_control.sh&
    ```
    to run script even after closin terminal window.
