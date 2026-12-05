// arduino program to display morse code for any string
// written by Prathamesh Gandule <prathameshgandule1@gmail.com>

#include <Arduino.h>

#define LED 2

#define UNIT 400

#define DOT_DELAY (UNIT)
#define DASH_DELAY (3 * UNIT)

#define SYM_DELAY (UNIT)
#define LETTER_DELAY (3 * UNIT)
#define WORD_DELAY (7 * UNIT)

void disp_dot(){
  Serial.println("[ PRINT ] [.]");
  digitalWrite(LED, HIGH);
  delay(DOT_DELAY);
}

void disp_dash(){
  Serial.println("[ PRINT ] [-]");
  digitalWrite(LED, HIGH);
  delay(DASH_DELAY);  
}

void disp_sym_delay(){
  Serial.println("[ DELAY ] SYM");
  digitalWrite(LED, LOW);
  delay(SYM_DELAY);
}

void disp_letter_delay(){
  Serial.println("[ DELAY ] LETTER");
  digitalWrite(LED, LOW);
  delay(LETTER_DELAY);
}

void disp_word_delay(){
  Serial.println("[ DELAY ] WORD");
  digitalWrite(LED, LOW);
  delay(WORD_DELAY);
}

void disp(char input){
  switch(input){
    case '.':
      disp_dot();
      break;
    case '-':
      disp_dash();
      break;
    case '1':
      disp_sym_delay();
      break;
    case '2':
      disp_letter_delay();
      break;
    case '3':
      disp_word_delay();
      break;
    default:
      Serial.println("[ ERROR ] unknown instruction, skipping over...");
  }
}

const char* get_disp_instructions(char letter){
  switch(letter){
    case 'a':
      Serial.println("[ DSPLY ] [a]");
      return ".1-2";
    case 'b':
      Serial.println("[ DSPLY ] [b]");
      return "-1.1.1.2";
    case 'c':
      Serial.println("[ DSPLY ] [c]");
      return "-1.1-1.2";
    case 'd':
      Serial.println("[ DSPLY ] [d]");
      return "-1.1.2";
    case 'e':
      Serial.println("[ DSPLY ] [e]");
      return ".2";
    case 'f':
      Serial.println("[ DSPLY ] [f]");
      return ".1.1-1.2";
    case 'g':
      Serial.println("[ DSPLY ] [g]");
      return "-1-1.2";
    case 'h':
      Serial.println("[ DSPLY ] [h]");
      return ".1.1.1.2";
    case 'i':
      Serial.println("[ DSPLY ] [i]");
      return ".1.2";
    case 'j':
      Serial.println("[ DSPLY ] [j]");
      return ".1-1-1-2";
    case 'k':
      Serial.println("[ DSPLY ] [k]");
      return "-1.1-2";
    case 'l':
      Serial.println("[ DSPLY ] [l]");
      return ".1-1.1.2";
    case 'm':
      Serial.println("[ DSPLY ] [m]");
      return "-1-2";
    case 'n':
      Serial.println("[ DSPLY ] [n]");
      return "-1.2";
    case 'o':
      Serial.println("[ DSPLY ] [o]");
      return "-1-1-2";
    case 'p':
      Serial.println("[ DSPLY ] [p]");
      return ".1-1-1.2";
    case 'q':
      Serial.println("[ DSPLY ] [q]");
      return "-1-1.1-2";
    case 'r':
      Serial.println("[ DSPLY ] [r]");
      return ".1-1.2";
    case 's':
      Serial.println("[ DSPLY ] [s]");
      return ".1.1.2";
    case 't':
      Serial.println("[ DSPLY ] [t]");
      return "-2";
    case 'u':
      Serial.println("[ DSPLY ] [u]");
      return ".1.1-2";
    case 'v':
      Serial.println("[ DSPLY ] [v]");
      return ".1.1.1-2";
    case 'w':
      Serial.println("[ DSPLY ] [w]");
      return ".1-1-2";
    case 'x':
      Serial.println("[ DSPLY ] [x]");
      return "-1.1.1-2";
    case 'y':
      Serial.println("[ DSPLY ] [y]");
      return "-1.1-1-2";
    case 'z':
      Serial.println("[ DSPLY ] [z]");
      return "-1-1.1.2";
    case ' ':
      Serial.println("[ DSPLY ] [space]");
      return "3";
    default:
      Serial.println("[ ERROR ] unknown char");
      return "";
  }
}

void disp_msg(String msg){
  const char* instr_str = "";
  for(char letter : msg){
    instr_str = get_disp_instructions(letter);
    for(int i = 0; instr_str[i] != '\0'; i++) {
      disp(instr_str[i]);
    }
  }
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  String message = "prathamesh";
  disp_msg(message);
  Serial.println("\nPrinting "+message+"\n");
  delay(5000);
}
