/**
 * File System
 * 
 * It's in the name, Handles all things related to the File System. 
 * - Allows Directory creation
 * - Allows Directory removal
 * - Allows File Creation
 * - Allows File Removal
 */

// Includes
#include "../types.h"
#include "../filesystem.h"
#include "../framebuffer.h"
#include "../keyboard.h"

// Config
struct FPT mainFPT;

// UTILITIES

/**
 * getEntryHeader - A Function for other systems to get the entryHeader, 
 * abstracts the FPT to otehr systems
 * 
 * @return The Entry Header
 */
struct Header* getEntryHeader(){
    return &mainFPT.entryHeader;
}

/**
 * getSection - A function for other systems to get any section of the FPT
 * abstracts the FPT to other systems
 */
struct Section* getSection(int idx){
    return &mainFPT.FPTSections[idx];
}

/**
 * loadName - Loads a destination fixed buffer with the src, given its length, 
 * uses two pointer :), but still O(n) :(, but in reality its O(n / 2) ;)
 * 
 * @param destination The destination buffer
 * @param src The source Buffer
 * @param len The length of the name
 */
void loadName(u8int* destination, u8int* src, int len){

    int p1 = 0; int p2 = len;
    while (!(p1 > p2)){
        destination[p1] = src[p1];
        destination[p2] = src[p2];

        p1++; p2--;
    }

}

/**
 * recursedRemoval - A dedicated function for recursively removing a directory
 * Starts from this section, loops through its headers, recurse through those. 
 * for each section which the headerCount = 0, return
 * 
 * @param sectionIndex The starting section index
 */
void recursedRemoval(u32int sectionIndex){

    struct Section* currentSection = &mainFPT.FPTSections[sectionIndex];

    // recursively remove the headers
    for (int i = 0; i < MAX_SECTION_HEADERS; i++){

        struct Header* currentHeader = &currentSection->headers[i];

        // if the heaader has not been used at all.
        // a pure header is an header which has no name 
        if (currentHeader->name[0] == '\0'){
            continue;
        }

        recursedRemoval(currentHeader->sectionIndex);
        
        // mark as free header
        // a free header has no file or directory
        currentHeader->fileHandler = 0;
        currentHeader->type_and_attr = 0;
    }

}

/**
 * getNewHeader - Gets a free header to use as a directory or a file from the specified section
 * 
 * @param sectionIndex The section to get the new header from.
 */
struct Getter getNewHeader(u32int sectionIndex){
    struct Section* currentSection = &mainFPT.FPTSections[sectionIndex];
    struct Getter newGetter;

    // Find a free header or check if the section is filled
    // A free header is an header with no file (handler = 0) and its not a directory (type_and_attr = 0)
    int p1 = 0; int p2 = MAX_SECTION_HEADERS - 1;
    while (!(p1 >= p2)){

        // Get headers
        struct Header* p1Header = &(*currentSection).headers[p1];
        struct Header* p2Header = &(*currentSection).headers[p2];

        if (p1Header->fileHandler == 0 && p1Header->type_and_attr != 1){
            newGetter.filledSection = 0;
            newGetter.headerIdx = p1;
            break;
        }

        if (p2Header->fileHandler == 0 && p2Header->type_and_attr != 1){
            newGetter.filledSection = 0;
            newGetter.headerIdx = p2;
            break;
        }

        newGetter.filledSection = 1;
        p1++; p2--;
    }

    return newGetter;
}

// MAIN

/**
 * initFPT - Initializes the FPT (File Partitioning Table)
 */
void initFPT(){

    // set the Entry Header's section, its name and identifier
    mainFPT.entryHeader.sectionIndex = 0;
    mainFPT.entryHeader.type_and_attr = 1;

    // load the header name
    loadName(mainFPT.entryHeader.name, (u8int*)"myos", 4);
}

/**
 * createDirectory - Creates a new directory in the 
 * specified section and links it to teh specified header
 * 
 * @param sectionIndex The section with the header that links to the new dir
 * @param headInex The header that holds info about this new dir
 * @param dirName The directory Name
 * @param nameLen The directory's name len
 */
void createDirectory(u32int sectionIndex, u8int* dirName, int nameLen){
    // Gets a free header for the new directory
    struct Getter newGetter = getNewHeader(sectionIndex);

    // Gets the New Directory Section
    u32int newSectionIdx = (2 * sectionIndex) + newGetter.headerIdx + 1;
    struct Section* currentSection = &mainFPT.FPTSections[sectionIndex];
    if (newSectionIdx > MAX_SECTIONS) return;
    
    // Create a new directory
    struct Header* newH = &(*currentSection).headers[newGetter.headerIdx];
    newH->sectionIndex = newSectionIdx;
    newH->type_and_attr = 1;

    loadName(newH->name, dirName, nameLen);
}

/**
 * createFile - Creates a new Header with its 
 * type set to file and its handler set to the handler 
 * 
 * @param sectionIndex The section for the file
 * @param handler The simulate function handler for this file
 * @param fileName The file Name
 * @param nameLen The length of the fileName
 */
void createFile(u32int sectionIndex, void (*handler)(), u8int* fileName, int nameLen){

    // Get the section status and a freeHeader (if avaliable)
    struct Section* currentSection = &mainFPT.FPTSections[sectionIndex];
    struct Getter newGetter = getNewHeader(sectionIndex);

    // If there is no free header
    if (newGetter.filledSection == 1) return;

    // Create a new file
    struct Header* newH = &(*currentSection).headers[newGetter.headerIdx];
    newH->sectionIndex = sectionIndex;
    newH->type_and_attr = 0;
    newH->fileHandler = (u32int) handler;

    loadName(newH->name, fileName, nameLen);
}

/**
 * removeDir - Recursively removes a directory from teh FPT
 * 
 * @param sectionIndex The headers's section
 * @param headerIdx The Header Dir to remove
 */
void removeDir(u32int sectionIndex, u32int headerIdx){

    struct Section* currentSection = &mainFPT.FPTSections[sectionIndex];
    struct Header* currentHeader = &(*currentSection).headers[headerIdx];

    // if it is a file return
    if (currentHeader->type_and_attr == 0) return;

    // start removal
    recursedRemoval(currentHeader->sectionIndex);

    // mark as free header
    // a free header has no file or directory
    currentHeader->type_and_attr = 0;
    currentHeader->fileHandler = 0;
}

/**
 * removeFile - Recursively removes a file from teh FPT
 * 
 * @param sectionIndex The headers's section
 * @param headerIdx The Header file to remove
 */
void removeFile(u32int sectionIndex, u32int headerIdx){
    struct Section* currentSection = &mainFPT.FPTSections[sectionIndex];
    struct Header* currentHeader = &(*currentSection).headers[headerIdx];

    // if it is a directory return
    if (currentHeader->type_and_attr == 1) return;

    // mark as free header
    // a free header has no file or directory
    currentHeader->type_and_attr = 0;
    currentHeader->fileHandler = 0;   
}