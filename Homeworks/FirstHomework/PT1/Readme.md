I had the idea to implement a Rick Roll in this code because I thought it would be an interesting way to make the most out
of the somewhat simple prompt. Due to me not knowing much about music theory I do not know how to convert the song ("Never 
Gonna Give You Up" by Rick Astley) from its original format to the particular tones, I searched on Google "Rick Roll Arduino" 
and the "RickRoll.ino" code that is a part of this submission showed up as the first link
(https://projecthub.arduino.cc/rowan07/rickroll-piezo-buzzer-b3d9fd). 

As is established in the file itself, I copy pasted the code onto it, changing only the names of setup, loop and the pin that
the beeper is connected to since I am using the one that was specified in the homework assingment. I claim no other part 
of that code as my own and it is instead the intelectual property of Rowan Packard (as per the self-citation provided in the file).
Additionally as they say, the song "Never Gonna Give You Up" is the intelectual property of Rick Astley.

When running this project, run "PT1.ino" and not "RickRoll.ino" I tried to get RickRoll to be a header file but it turned out 
to be a larger effort than I thought it would be since normally I use header files than others have made, and seldom have I
coded my own.

In regards to the code, the Rick Roll does add an extra loop to the execution. However this extra loop is not needed for the
correct functioning of the code. You are able to fully comment it out and it will still work as intended (lines 38-46 inclusive).

When I uploaded a zip a lot of extra files that are not really meant to be there were uploaded too. Thus I decided to reupload with only the files that are needed. 

Pt 2 is its own file, the other two are not needed and it is discouraged to have them in the same folder as the setup{} and loop{} function of from pt1 will cause interference with one another. Nothing else is needed for this file to run, just having the pins in the correct file.