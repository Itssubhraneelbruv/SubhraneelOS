void printf(const char* str, unsigned char color = 0x0F)  // 0x0F = white on black
{
    unsigned short* VideoMemory = (unsigned short*)0xb8000;

    for(int i = 0; str[i] != '\0'; i++)
        VideoMemory[i] = (color << 8) | str[i];   // put color in high byte, char in low
}

void clearScreen(unsigned char color = 0x0F)
{
    unsigned short* VideoMemory = (unsigned short*)0xb8000;
    for(int i = 0; i < 80 * 25; i++)              // 80 columns x 25 rows
        VideoMemory[i] = (color << 8) | ' ';      // blank cell with chosen background
}

extern "C" void kernelmain(void* multiboot_structure, unsigned int magicnumber)
{
    clearScreen(0x1F);                 // 0x1 = blue background, 0xF = white text
    printf("Hello world", 0x1F);
    while(1);
}