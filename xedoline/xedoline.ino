int in1 = 8, in2 = 9, in3 = 10, in4 = 11; //khai báo chân in
int gts1, gts2, gts3;// khai báo giá trị của cảm biến dò line
int s1 = 2, s2 = 4, s3 = 6;//khai báo chân line
int e1 = 3, e2 = 5;//khai báo chân xung 
float distime;
unsigned long timenow,lastime = 0; //tính khoảng cách tgian 
int gtvalue;
int nomal = 107;//max speed normal
int temp = -1;//tinhieu lane giữa
float left = 0.0, right = 0;//tocdodongco
int tinhieutrai =-1;
int tinhieuphai =-1;
float error =0;
float setpoint =0;
float kp =29,ki = 0.45,kd = 6.9,D,I,P;
float pe =0; // giá trị quá khứ của sai số =0;
;
float out =0.0;//giá trị trả về của PID
void setup() //khai báo chân INPUT, OUTPUT
{
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(s1, INPUT);
  pinMode(s2, INPUT);
  pinMode(s3, INPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(e1, OUTPUT);
  pinMode(e2, OUTPUT);
}


void readvalue() {
  gts1 = digitalRead(s1);//đọc giá trị cảm biến
  gts2 = digitalRead(s2);
  gts3 = digitalRead(s3);
  if (gts1 == 0 && gts2 == 0 && gts3 == 0&& tinhieutrai ==1) 
  {
    gtvalue = -5;
  } 
  else if (gts1 == 0 && gts2 == 0 && gts3 == 0&& tinhieuphai ==1) 
  {
    gtvalue = 5;
  } 
  else if (gts1 == 1 && gts2 == 1 && gts3 == 1&&tinhieuphai ==1) 
  {
    gtvalue = 7;
  } 
  else if (gts1 == 1 && gts2 == 1 && gts3 == 1&&tinhieutrai ==1) 
  {
    gtvalue = -7;
  } 
  else if (gts1 == 0 && gts2 == 1 && gts3 == 1) 
  {
    gtvalue = 8;
    tinhieuphai =1;
    temp = 0;
   
  } 
  else if (gts1 == 1 && gts2 == 1 && gts3 == 0)
  {
    gtvalue = -8;
    tinhieutrai=1;
    temp = 0;
  } 
  else if (gts1 == 1 && gts2 == 0 && gts3 == 0) 
  {
    gtvalue = -2;
    tinhieutrai=1;
    temp = 0;
  } 
   else if (gts1 == 0 && gts2 == 0 && gts3 == 1) 
  {
    gtvalue = 2;
    tinhieuphai =1;
    temp = 0;
    
  } 
  else if (gts1 == 0 && gts2 == 1 && gts3 == 0)
  {
    
    gtvalue = 0;
    tinhieutrai=0;
    tinhieuphai =0;
    temp = 1;
  
  } 
 
  else if (gts1 == 0 && gts2 == 0 && gts3 == 0 && temp == 1) 
  {
    gtvalue = 1;
  } 
  else 
  {
    gtvalue = 1;
  }
}

void motorcontrol(int leftmt, int rightmt) 
{
  if (leftmt >= 0) 
  {
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
  } 
  else 
  {
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
  }
  if (rightmt >= 0) 
  {
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
  } else 
  {
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
  }
  analogWrite(e1, abs(leftmt));
  analogWrite(e2, abs(rightmt));
}
void PID(float e)
{
  timenow = millis();
  distime = (timenow - lastime) / 1000.0;
  lastime = timenow;
  P = e;
  I += e * distime;
  D= (e - pe) / distime;
  out = kp*P + ki*I + kd*D;
  pe = e;
  I = constrain(I,-50,50);
  out =constrain(out,-355,180);
  
}

void loop() {

  readvalue();//đọc giá trị hiện tại
  error = gtvalue - setpoint;//sai số bị lệch
  PID(error);
  Serial.print(gtvalue);
  Serial.print("   ");
 // ProcessValue(gtvalue);

  left = nomal - out+15;
  right = nomal + out+45;

 left = constrain(left,-135,250);
 right = constrain(right,-135,250); //giới hạn giá trị xung

 Serial.print(distime);
  Serial.print("   ");
  Serial.print(left);
  Serial.print("   ");
  Serial.print(right);
  Serial.println(" ");

  motorcontrol(right,left);//truyền xung đến cho động cơ
  
  //Serial.println(dis);
  delayMicroseconds(10);
}

