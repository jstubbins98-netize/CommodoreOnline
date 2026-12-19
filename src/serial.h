unsigned char serial_open(unsigned char speed);
void serial_close(void);
unsigned char serial_read(void);
void serial_write(const unsigned char *data, unsigned char len);
