# All code created by CPL 
# The music playing code was found by looking up play music on laptop from python and this was the 5th result: https://www.cs.carleton.edu/faculty/dmusicant/cs232w20/pages/page470460.html with the exeption of using an array to store the songs, that was an idea from this youtube video: https://www.youtube.com/watch?v=xf71dRBRP6o 


# Import dependencies
import random
import pygame
import serial 

# This code is based on the code from class, I simply modified it to the actual ports in my hardware
arduino = serial.Serial('/dev/cu.usbserial-0001', 9600)
kioskESP = serial.Serial('/dev/cu.usbmodem3101', 115200)
bathRoomESP = serial.Serial('/dev/cu.usbmodem1101', 922190)

# Create our album of songs, there's only 4 songs so the necesity for a specific folder was not seen which is why I am not using os (I know of it from my previous experience )
album = ["Teenagers.mp3", "Soltero Hasta La Tumba.mp3", "Starships.mp3"]

# Initialize the music playing mixer from pygame
pygame.mixer.init()
# A flag for our music playing. Again something to implement 
playing = 0

while (True):
    # Read the state of the buttons in the arduino (only using 1 at the time of oral submission but the base idea is present)
    buttonState = arduino.read(2)
    kioskState = buttonState[0]
    bathroomState = buttonState[1]

    # It is super weird and I am not fully sure why, but what is going on is that the switch reads not being presented with a magnet as a 1 and reading a magnet as a 0, that part is normal. The weird part is that if I check whether or not the state of the kiosk button is 0 the code stops working properly, so I need to check for whether the state of the button is not 1. Nothing code breaking just interesting and something that I need to work around
    if (kioskState == 1):
        # Send the current state of the kiosk to the ESP, this is mainly there so that we have something (small in size) that is being sent to the ESP so that it can read it with serial
        kioskESP.write(kioskState)
        # If we are not playing any songs, then choose a new random song
        if (playing == 0):
            song = random.randint(0,2)
            playing = 1
            pygame.mixer.music.load(album[song])
        # Interesting thing about python, I do not like it.
        # If you put the play function anywhere else it will not play when you want it (i.e when we have the magnet near).
        # We void the use of the time.sleep that is normally needed because of the several delays that we have in the ESP32 execution
        pygame.mixer.music.play()
        pygame.mixer.music.set_volume(0)
    # If we want to play music, make the volume 1(i.e. as loud as we can)
    elif (kioskState != 1): 
        playing = 0
        pygame.mixer.music.set_volume(1)
    # If we receive any bytes from the button at the bathroom
    if (bathroomState == 1):
        bathRoomESP.write(bathroomState)

    # Make sure that the magnets are working correctly by printing them to the console, this serves as a double edged help in the sense that it also adds a delay to the overall execution of the code which is appreciated    
    print("Kiosk", kioskState)
    print("Bathroom", bathroomState)