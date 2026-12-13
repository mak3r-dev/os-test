/**
 * Terminal
 * 
 * Handles All things related to the Terminal
 * - Allows Writing characters to the terminal
 * - Allows Deleting characters from the terminal
 * - Allows Command Input & Handling to teh terminal
 * - Works with the FPT load in directories and run files wit commands
 */

// Includes
#include "../terminal.h"
#include "../framebuffer.h"
#include "../types.h"
#include "../input.h"
#include "../filesystem.h"
#include "../input.h"

// Config
u8int doNotRest = 1;
struct Terminal terminal;

s8int* terminalCommands[COMMAND_COUNT] = {
    "echo","help","clear","shutdown","mkdir","cd","mkfile","ls","version","rm"
};

void (*commandHandlers[COMMAND_COUNT])() = {
    echo, help, clear, shutdown, mkdir, cd, mkfile, ls, version, rm
};

s8int* commandDescription[COMMAND_COUNT] = {
    "prints texts in the terminal",
    "lists the available commands",
    "clears the screen",
    "shutdowns the System",
    "makes a new directory",
    "changes to the given directory",
    "makes a new file",
    "lists the files and directories in a directory",
    "prints the system version",
    "removes a specified directory",
};

// UTILITIES

/**
 * strCmp - Compares two string to see if they are equal
 * 
 * @param str1 The first string
 * @param str2 The second string
 * @param len  The len of the string
 */
u8int strCmp(u8int* str1, u8int* str2, int len){
    
    for (int i = 0; i < len; i++){
        if (str1[i] == str2[i]) continue;
        return 0;
    }

    return 1;
}

/**
 * getStrLen - gets a strings len
 * 
 * @param str Behold! The Oh so great string to derive the glorified length from.
 */
int getStrLen(u8int* str){

    int len = 0;
    while(1){      
        char cChar = str[len];   
        if (cChar == '\0') break;   
        len++;
    }

    return len;
}

// MAIN

/**
 * initTerminal - Initializes the Terminal
 * 
 * Subscribes to keyboard Interrupt for custom character handling
 */
void initTerminal(){

    // Initialization
    terminal.path[0].FPTHeader = getEntryHeader();
    terminal.path[0].FPTSection = (*terminal.path[0].FPTHeader).sectionIndex;
    terminal.OP = 1;

    int len = getStrLen(terminal.path[0].FPTHeader->name);
    updateDirPathStr((*terminal.path[0].FPTHeader).name, len, 1, 0);

    // print current directory to terminal
    printDir();

    // Main loop
    startLoop();
}

/**
 * startLoop - starts the keyboard loop to recieve characters
 */
void startLoop(){

    while(doNotRest){
        u8int character = getc();
        
        if (character == '\0'){
            ISubscribe(routeTerminalChar);
            doNotRest = 0;
        }else{
            routeTerminalChar(character);
        }
    }
}

/**
 * addDirPath - Adds a Directory path to the strc for printing
 * 
 * @param pathName the new path to add
 * @param nameLen the len of teh path str
 * @param action specifies whetehre we are moveing the directory str of 
 * namelen or adding directory str of namelen
 * 1 = adding, 0 = removing
 * @param addBackSlash Adds a backslash to teh file string, if 1
 */
void updateDirPathStr(u8int* pathName, int nameLen, u8int action, __attribute__((unused)) u8int addBackSlash){

    // Only add backslah on added path string
    if (addBackSlash && action){
        terminal.dirPathStr[terminal.dirPathStrIdx] = '/';
        terminal.dirPathStrIdx++;
    }

    // Adding
    if (action){
        for (int i=0; i < nameLen; i++){
            terminal.dirPathStr[terminal.dirPathStrIdx] = pathName[i];
            terminal.dirPathStrIdx++;
        }

    // Removing
    }else{
        terminal.dirPathStrIdx -= nameLen + 1;
    }

}

/**
 * printDir - prints teh current directory to the terminal.
 */
void printDir(){
    u8int prevFg = getFg();

    // prints the full path.
    setFg(GREEN);
    printString(terminal.dirPathStr, terminal.dirPathStrIdx);
    printString((u8int*)" >",2);
    setFg(prevFg);
}

/**
 * singleTabCommand - Handles a single tab command match
 * 
 * @param cmdIdx The command index in the command buffer.
 */
void singleTabCommand(u32int cmdIdx){

    // comamand len
    char* command = terminalCommands[cmdIdx];
    int cmdLen = getStrLen((u8int*) command);

    // calculate & append remaining len
    for (int i = terminal.cmdIdx; i < cmdLen; i++){
        char cChar = command[i];
        handleCharacter(cChar);
    }
}

/**
 * hasPrefix - Checks if a typed string has a prefix
 * 
 * @param cmd the original string to check against
 * @param typed the typed string
 * @param typedLen the len of the typed string
 */
int hasPrefix(char* cmd, u8int* typed, u32int typedLen){
    for (u32int i = 0; i < typedLen; i++){
        if (cmd[i] != (char) typed[i]) return 0; // mismatch
    }
    return 1;
}

/**
 * handleTab - Handles Action related to the Tab Key.
 */
void handleTab(void){
    if (terminal.cmdIdx < 1) return;

    terminal.tabCmdIdx = 0;
    for (int i = 0; i < COMMAND_COUNT; i++){
        if (hasPrefix(terminalCommands[i], terminal.command, terminal.cmdIdx)){
            terminal.tabCommands[terminal.tabCmdIdx] = i;
            terminal.tabCmdIdx++;
        }
    }

    if (terminal.tabCmdIdx == 1){
        singleTabCommand(terminal.tabCommands[0]); 

    } else if (terminal.tabCmdIdx > 1){
        newLine();
        printString((u8int*) "All Possibilities: ", 19);
        newLine();

        for (u32int m = 0; m < terminal.tabCmdIdx; m++){
            char* command = terminalCommands[terminal.tabCommands[m]];
            printString((u8int*) command, getStrLen((u8int*) command));
            writeChar(' ');
        }

        newLine();
        printDir();
    }

    terminal.tabCmdIdx = 0;           
}

/**
 * handleDelete - Handles action related to the delete key :)
 */
void handleDelete(){

    // if no command has been inputted, delete no character
    if (terminal.cmdIdx == 0) return;
    
    // Data Inputted
    if (terminal.dataIdx > 0){
        delChar();
        terminal.command[terminal.dataIdx] = '\0';
        terminal.dataIdx--;
    }

    // if there is no data, no spacebar has been pressed to switch operations 
    // and command has been inputted, delete a command character
    if (terminal.dataIdx == 0 && terminal.OP == 1 && terminal.cmdIdx > 0){
        delChar();
        terminal.command[terminal.cmdIdx] = '\0';
        terminal.cmdIdx--;
    }

    // Data not inputted and spacebar pressed and the command has been inputted, 
    if (terminal.dataIdx == 0 && terminal.OP != 1 && terminal.cmdIdx > 0){
        terminal.OP = 1;
        delChar();
    }   

}

/**
 * handleEnter - Handles action related to the Enter key :)
 */
void handleEnter(){

    // If there is no command to run
    if (terminal.cmdIdx == 0){
        newLine();
        printDir();
    }

    // if there is a command to run
    if (terminal.cmdIdx > 0){
        // Command Handling
        runCommand();      
    }
}

/**
 * handleSpace - Handles action related to the spacebar :)
 */
void handleSpace(){

    // return if the space bar is press 
    // and no command has been inputted
    if (terminal.cmdIdx == 0){
        writeChar(' ');
        return;
    }
    
    // Swap Operations
    // if OP == 1, OP == 0, for data input
    // if OP == 0, OP == 1, for command inputs
    if (terminal.dataIdx == 0){
        writeChar(' ');
        terminal.OP = !terminal.OP;  
    } 

    if (terminal.dataIdx > 0){
        handleCharacter(' ');
    }
}

/**
 * handleCharacter - Handles action related to any other character :)
 */
void handleCharacter(char character){
    u8int prevFg = getFg();

    // Command Operation
    if (terminal.OP == 1){
        setFg(YELLOW);
        // store the command character and increment
        terminal.command[terminal.cmdIdx] = character;
        terminal.cmdIdx++;
    }

    // Data Operation
    if (terminal.OP == 0){
        setFg(WHITE);
        // store the command charater and increment
        terminal.data[terminal.dataIdx] = character;
        terminal.dataIdx++;
    }

    writeChar(character);
    setFg(prevFg);
}

/**
 * routeTerminalChar - routes a keyboard character to its appropriate handlers
 * 
 * @param chacracter The inputted keyboard character
 */
void routeTerminalChar(char character){
    switch (character){

        // Enter
        case '\n': handleEnter();
            break;
         
        // BackSpace
        case '\b' : handleDelete();
            break;

        // Space
        case ' ' : handleSpace();
            break;

        // Tab
        case '\t': handleTab();
            break;

        // Normal Character
        default: handleCharacter(character);
            break;
    }

    doNotRest = 1;
    startLoop();
}

/**
 * resetCommandEntry - Resets the Command entry after successful execution :)
 */
void resetCommandEntry(){
    // write a new line with terminal init
    printDir(); 

    // resets data index to 0
    while(terminal.cmdIdx != 0){
        terminal.command[terminal.cmdIdx] = '\0';
        terminal.cmdIdx--;
    }

    while(terminal.dataIdx != 0){
        terminal.data[terminal.dataIdx] = '\0';
        terminal.dataIdx--;
    }

    // reset OP to command
    terminal.OP = 1;
}

/**
 * printCommandError - prints an error if a comand is not found
 */
void printCommandError(){
    newLine();

    // store previous foreground
    u8int prevFg = getFg();

    setFg(RED);
    printString((u8int*)"Error : Command Not Recognized",31);
    setFg(prevFg);

    newLine();
}

/**
 * printDataError - prints an error if a data which is neede for a command is not found
 */
void printDataError(){
    newLine();

    // store previous foreground
    u8int prevFg = getFg();

    setFg(RED);
    printString((u8int*)"Error : Need Data, None Provided!",33);
    setFg(prevFg);

    newLine();
}

/**
 * checkData - Checks if a data is vailable for a given command
 * 
 * @return 1 if data exists and 0 if not
 */
int checkData(){
    if (terminal.dataIdx == 0){
        printDataError();
        return 0;
    };

    return 1;
}

/**
 * runCommand - Runs a command :)
 */
void runCommand(){

    // if no command is found
    u8int commandFound = 0; 
    
    for (int i=0; i < COMMAND_COUNT; i++){

        int strLen = getStrLen((u8int*)terminalCommands[i]);
        if(strCmp(terminal.command, (u8int*)terminalCommands[i], strLen)){
            commandFound = 1;
            commandHandlers[i]();
        }
    }

    if (commandFound == 0){
        printCommandError();
    }

    resetCommandEntry();
}

// TERMINAL COMMANDS

/**
 * echo - prints the text in the terminal ;}
 */
void echo(){
    newLine();

    // if there is no data
    if (checkData() == 0) return;

    printString(terminal.data, terminal.dataIdx);
    newLine(); 
}

/**
 * help - List the available commands
 */
/**
 * help - Prints all the command available
 */
void help(){
    // ls should not take in any data
    if (terminal.dataIdx > 0) return;   

    newLine();

    // print all commands
    for (int i = 0; i < COMMAND_COUNT; i++){
        char* command = terminalCommands[i];
        int cmdLen = getStrLen((u8int*) command);

        // print command
        writeChar(' ');
        printString((u8int*) command,cmdLen);
        
        if (cmdLen < MAX_COMMAND_LEN){

            for (int i=0; i < MAX_COMMAND_LEN - cmdLen; i++){
                writeChar(' ');
            }
        }

        printString((u8int*) " - ",3);

        char* cmdDescription = commandDescription[i];
        int desLen = getStrLen((u8int*) cmdDescription);

        u8int oldFg = getFg();
        setFg(LIGHT_BLUE);
        printString((u8int*) cmdDescription, desLen);
        setFg(oldFg);

        newLine();
    }
}

/**
 * clear - Clears the screen :)
 */
void clear(){ 
    // clear should not take in any data
    if (terminal.dataIdx > 0) return;

    clearScreen(); 
}

/**
 * shutdown - Shutdowns the System ;)
 */
void shutdown(){
    // shutdown should not take in any data
    if (terminal.dataIdx > 0) return;

    shutdown_asm();
}

/**
 * mkdir - Makes a new directory :)
 */
void mkdir(){
    // if there is no data
    if (checkData() == 0) return;

    createDirectory(
        terminal.path[terminal.pathIdx].FPTHeader->sectionIndex, 
        terminal.data, 
        terminal.dataIdx
    );

    newLine(); 

}

/**
 * mkfile - Makes a new file :)
 */
void mkfile(){}

/**
 * cd - changes directory :)
 */
void cd(){
    // if there is no data
    if (checkData() == 0) return;

    // specifies if you are going back 1 directory or moving forward
    // 0 = forward, 1 = back
    u8int action = 0, dir_file_found = 0;
    if (terminal.data[0] == '.' && terminal.data[1] == '.') action = 1;
    
    // Backwards
    if (action == 0){

        struct Section* currentSection = getSection(
            (*terminal.path[terminal.pathIdx].FPTHeader).sectionIndex
        );

        for (int i=0; i < MAX_SECTION_HEADERS; i++){

            if (strCmp(currentSection->headers[i].name, terminal.data, terminal.dataIdx)){        
                terminal.pathIdx++;
                dir_file_found = 1;

                terminal.path[terminal.pathIdx].FPTHeader = &currentSection->headers[i];
                terminal.path[terminal.pathIdx].FPTSection = terminal.path[terminal.pathIdx].FPTHeader->sectionIndex;
                break;
            }
        }

        if (dir_file_found == 0){
            newLine();
            printString((u8int*)"Directory was not found. Try using 'ls' to list directories", 59);
        }else{
            int strLen = getStrLen(terminal.data);
            updateDirPathStr(terminal.path[terminal.pathIdx].FPTHeader->name,strLen,1,1);
        }

    // foward
    } else if (action == 1 && terminal.pathIdx != 0){
        
       int len = getStrLen(terminal.path[terminal.pathIdx].FPTHeader->name);
       updateDirPathStr(terminal.path[terminal.pathIdx].FPTHeader->name, len, 0, 0);

       terminal.pathIdx--; 
    }

    newLine();
}

/**
 * ls - lists a direectory :)
 */
void ls(){
    // ls should not take in any data
    if (terminal.dataIdx > 0) return;    

    // print all headers in the current section, adding '/' to directories
    struct Section* currentSection = getSection(terminal.path[terminal.pathIdx].FPTSection);
    u8int dirExist = 0;
    newLine();
    for (int i=0; i < MAX_SECTION_HEADERS; i++){
        
        struct Header* cHeader = &currentSection->headers[i];
        int nameLen = getStrLen(cHeader->name);

        // if directory
        if (cHeader->type_and_attr == 1){
            writeChar('/');
            printString(cHeader->name, nameLen);
            dirExist = 1;
        }else if (cHeader->type_and_attr == 0 && cHeader->fileHandler != 0){
            dirExist = 1;
            printString(cHeader->name, nameLen);
        }

    }

    if (dirExist == 0){
        printString((u8int*)"No Directories and/or files",28);
    }

    newLine();
}

/**
 * version - prints the os version :)
 */
void version(){
   newLine();
   printString((u8int*)"v.0.0.1",10); 
   newLine();
}

/**
 * removes a directory / file in the current directory
 */
void rm(){
    // if there is no data
    if (checkData() == 0) return;

    u32int sectionIdx = terminal.path[terminal.pathIdx].FPTSection;
    struct Section* section = getSection(terminal.path[terminal.pathIdx].FPTSection);

    // rm dir
    u8int dir_file_found = 0;
    for (int i=0; i < MAX_SECTION_HEADERS; i++){

        if (strCmp(section->headers[i].name, terminal.data, terminal.dataIdx)){   
            dir_file_found = 1;     

            if (section->headers[i].type_and_attr == 1){
                removeDir(sectionIdx, i);
            }else{
                removeFile(sectionIdx, i);
            }
            
            break;
        } 
    }
   
    if (dir_file_found == 0){
        newLine();
        printString((u8int*)"Directory was not found. Try using 'ls' to list directories", 59);
    }

    newLine();
}