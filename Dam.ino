#include <Servo.h>

const int UP_LIMIT = 800;
const int DOWN_LOW_LIMIT = 600;
const int DOWN_HIGH_LIMIT = 800;

int UpSensor = A0;      // 댐쪽 수위센서 A0핀 설정
int DownSensor = A3;    // 아래쪽 센서

Servo servo;

int ModeBtn = 11;   // MANUAL / AUTO 전환 버튼
int pumpBtn = 12;     // 수동 펌프 작동 버튼
int gateBtn = 13;   //  수문 작동 버튼
int manualLED = 10;   // MANUAL 상태 표시 LED;
int stateLedR = 9;    // 상태 표시 LED(R);
int stateLedG = 8;     // 상태 표시 LED(G)
int stateLedB = 7;     // 상태 표시 LED(B)
int workingLED = 5;     // 펌프 작동중 표시등
int motor = 4;   // 서보 모터
int AA = 3;   // 펌프 정방향
int AB = 2;   // 펌프 역방향

int is_Manual = 0;    // AUTO 상태로 시작
int pumpState = 0;    // 펌프 상태 (0: OFF, 1: ON)
int gateState = 0;    // 게이트 상태 (0: OFF, 1: ON)

int upValue;    // 윗 센서 값
int downValue;  // 아래 센서 값


int damValue = 0;                               // loop에서 사용할 변수 설정

void setup() 
{
  Serial.begin (9600);                    // 시리얼 통신 설정(보드레이트 9600)

  pinMode(ModeBtn,INPUT);
  pinMode(pumpBtn,INPUT);
  pinMode(gateBtn,INPUT);

  pinMode(manualLED, OUTPUT);
  pinMode(stateLedR, OUTPUT);
  pinMode(stateLedG, OUTPUT);
  pinMode(stateLedB, OUTPUT);

  pinMode(workingLED, OUTPUT);

  servo.attach(motor);
  servo.write(50); // 초기 서보 위치

  pinMode(AA, OUTPUT);  // AA를 출력 핀으로 설정
  pinMode(AB, OUTPUT);  // AB를 출력 핀으로 설정


}

void pumpControl(short state) {
  if (state == 1) {
    digitalWrite(workingLED, HIGH); // 작업 LED ON

    digitalWrite(AA, HIGH);     // 펌프 ON
    digitalWrite(AB, LOW);         // 역방향 핀 LOW
    gateState = 1;          // 게이트 상태 업데이트
  } else {
    digitalWrite(workingLED, LOW); 

    digitalWrite(AA, LOW);
    digitalWrite(AB, LOW);         // 역방향 핀 LOW
    gateState = 0;
  }
}


void checkLED() {

  if (downValue <= DOWN_LOW_LIMIT) {
    // 노란색
    digitalWrite(stateLedR, HIGH);
    digitalWrite(stateLedG, HIGH);
    digitalWrite(stateLedB, LOW);
  }else if (upValue >= UP_LIMIT) {
    // 빨간색
    digitalWrite(stateLedR, HIGH);
    digitalWrite(stateLedG, LOW);
    digitalWrite(stateLedB, LOW);
  } else{
    // 초록색
    digitalWrite(stateLedR, LOW);
    digitalWrite(stateLedG, HIGH);
    digitalWrite(stateLedB, LOW);
  }
}


void loop() {
  upValue = analogRead(UpSensor);
  downValue = analogRead(DownSensor);
  checkLED();

  Serial.println(downValue);

  if (digitalRead(ModeBtn) == LOW) { //스위치 모듈이 HIGH가 누르지 않은 상태이고 LOW가 누른 상태임
    is_Manual = 1 - is_Manual;
      // 버튼을 누르면 상태와 상관없이 펌프 정지
    pumpState = 0;
    servo.write(0);  // 서보 모터를 원위치로 복귀
    gateState = 0; 
    checkLED();
    delay(300);
  }

  if(is_Manual == 1){
    digitalWrite(manualLED, HIGH);
  }
  else{
    digitalWrite(manualLED,LOW);
  }

  if(digitalRead(pumpBtn) == LOW && is_Manual == 1){ //펌프 버튼
      pumpState = 1- pumpState;
      delay(300);
  }
    
    
  if (is_Manual == 0) {
    if (downValue <= DOWN_LOW_LIMIT || upValue >= UP_LIMIT) {
      pumpControl(1); // 펌프 작동
      pumpState = 1;  // 펌프 상태 업데이트
      gateState = 1;
    } else if (downValue >= DOWN_HIGH_LIMIT && upValue <= UP_LIMIT) {
      pumpControl(0); // 펌프 정지
      pumpState = 0;
      gateState = 0;
    }
  }else if(is_Manual == 1){
    if(pumpState == 1){
      pumpControl(1);
    } else{
      pumpControl(0);
    }
  }

  // 수문 제어
  if ((digitalRead(gateBtn) == LOW) && pumpState == 0 ) {
    if(gateState){    // state 가 1(ON) 이면
       gateState = 0; 
    }
    else{
      gateState = 1;
    }
  }

  if(gateState){    // state 가 1(ON) 이면
    servo.write(50);  // 서보 모터를 원위치로 복귀
  }
  else{
    servo.write(0); // 서보 모터를 회전
  }
}