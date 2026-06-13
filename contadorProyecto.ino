int latchPin = A3;
int clockPin = A5;
int dataPin = A4;
int subir = 2;
int bajar = 3;
int lcl = 4;
int vis = 5;
int res = 6;
int per = 7;

const int NUM[10]={ 
  B11111100, // 0
  B01100000, // 1 
  B11011010, // 2
  B11110010, // 3
  B01100110, // 4
  B10110110, // 5
  B10111110, // 6
  B11100000, // 7
  B11111110, // 8
  B11110110	 // 9
};

int unidades;
int decenas;
int centenas;
int univis;
int decvis;
int cenvis;
int prdo;


void setup() {
  pinMode(latchPin, OUTPUT);
  pinMode(clockPin, OUTPUT);
  pinMode(dataPin, OUTPUT);
}

void loop() {


    unidades = cont % 10; 
    decenas = (cont /10)%10; 
    centenas = (cont/100)%10; 

    univis = (cont/1000 )% 10; 
    decviss = (cont/10000)%10; 
    cenvis = (cont/100000)%10; 

    prd = (cont/100000)%10; 

    if (lcl==HIGH && subir==HIGH){
      if(centenas=<9 && unidades=>0)
      {cont++;}
    }

    else if (vis==HIGH && subir==HIGH){
      if(cenvis=<9 && univis=>0){
      cont+=1000;}
    }

    else if (lcl==HIGH && bajar==HIGH){
      if(centenas=<9 && unidades=>0){
      cont--;}
    }

    else if (vis==HIGH && bajar==HIGH){
      if(cenvis=<9 && univis=>0){
      cont-=1000;}
    }

    else if (lcl==HIGH && bres==HIGH){
      unidades=0;
      decenas=0;
      centenas=0;
    }

    else if (vis==HIGH && res==HIGH){
      univis=0;
      decvis=0;
      cenvis=0;
    }

    else if (prdo==HIGH){
      cont+=100000;

      if(prd>4)
      {prd=0;}
    }

    digitalWrite(latchPin, LOW);

    shiftOut(dataPin, clockPin, LSBFIRST, NUM[unidades]);
    shiftOut(dataPin, clockPin, LSBFIRST, NUM[decenas]);
    shiftOut(dataPin, clockPin, LSBFIRST, NUM[centenas]);

    shiftOut(dataPin, clockPin, LSBFIRST, NUM[univis]);
    shiftOut(dataPin, clockPin, LSBFIRST, NUM[decvis]);
    shiftOut(dataPin, clockPin, LSBFIRST, NUM[cenvis]);

    shiftOut(dataPin, clockPin, LSBFIRST, NUM[prd]);



    digitalWrite(latchPin, HIGH);
    delay(250);
  }
}