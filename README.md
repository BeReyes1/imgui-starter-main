# imgui-starter

I took the approach to write all of the code in logger.cpp. I used the instructor's idea of using a singleton. Instead of doing LogInfo and LogGameEvent which is  seperating all of it out, I decided to just do one function. You pass in the message, log level type, and if a game event. This makes it easier as it is one function. 

I had to refactor a few times such as creating the LogEntry struct and making a CreateLogMessage() function. I initially wrote it so that all of the message was constructed in LogMessage(). I changed this as I needed to change the color of the message so I moved it into a struct. When I realized I needed to save to a file, this also needed the CreateLogMessage() function which would read the struct and be used for printing to console and writing to file. 

I worked in Windows.
