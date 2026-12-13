
/** outb:
 *  Sends the given data to the given I/O port. Defined in io.s
 *
 *  @param port The I/O port to send the data to
 *  @param data The data to send to the I/O port
 */
void __attribute((cdecl)) outb(unsigned short port, unsigned char data);

/**
 * inb - Receive data from an io port
 * 
 * @param port The I/O port to recive data from.
 */
unsigned char __attribute((cdecl)) inb(unsigned short port);