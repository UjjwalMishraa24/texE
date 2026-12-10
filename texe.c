#include <stdio.h>
#include <ctype.h>
#include <unistd.h>
#include <termios.h>
#include <stdlib.h>

struct termios orig_termios;

//some error handling (salt bae)
void die(const char *s) {
  perror(s);
  exit(1);
}
// disables the cooked mode (to see chars in the term)
void disableRawMode() {
  if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios) == -1)
    die("tcsetattr");
}
//enableRawMode enables the cooked mode.
void enableRawMode() {
  if (tcgetattr(STDIN_FILENO, &orig_termios) == -1) die("tcgetattr");

  // comes from stdlib performs disableRawMode at exit of program.
  atexit(disableRawMode);

  struct termios raw = orig_termios;
  // stops program interrupt by ctrl+s & ctrl+q (software flow control)
  // acually ctrl+s creates a buffer of inputs but stops the inputs trasnfer
  // to the terminal till we press ctrl+q which empties it all at once.
  // i have done it practically and seen it so trust me bruhhh!!!
  // ICRNL stop the ctrl+m from mimicking the enter pressed in terminal for new line.
  // the last three can be juggled as they depend on term emulators may be yeah maybe nahh. 
  raw.c_iflag &= ~(IXON | ICRNL | BRKINT | INPCK | ISTRIP);

  // stops echoing(text appear in terminal in cooked mode) 
  // & ICANON turns off canonical or cooked mode
  // & ISIG this stops the process cancellation by ctrl+q or ctrl+z
  // this ISIG also works for mac users as they press ctrl+y just waits 
  // for the input in their case
  // IEXTEN just disables the ctrl+v.
  raw.c_lflag &= ~(ECHO | ICANON | ISIG | IEXTEN);
  
  // stopping all output processing.
  raw.c_oflag &= ~(OPOST);

  // this is not a flag its just bitmask.
  raw.c_cflag |= (CS8);

  // time bounding the read function 
  raw.c_cc[VMIN] = 0;
  raw.c_cc[VTIME] = 1;


  if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1) die("tcsetattr");
}

int main (){

  enableRawMode();
  
  //just prints the chars with their ASCII values basides them.
  while(1){
    char c = '\0';
     
    if (read(STDIN_FILENO, &c, 1) == -1 && errno != EAGAIN) die("read");
    if (iscntrl(c)) {
    printf("%d\r\n",c);
    }
    else {
      printf("%d (%c)\r\n",c,c);

    }
    if (c == 'q') {
      break;
    }
}

  return 0;
}
