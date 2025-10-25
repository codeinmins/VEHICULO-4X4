/***** P I N E S *****/
// Motores (lado izquierdo)
const int ENA = 5; // PWM
const int IN1 = 2; // dir A1
const int IN2 = 3; // dir A2
// Motores (lado derecho)
const int ENB = 6; // PWM
const int IN3 = 4; // dir B1
const int IN4 = 7; // dir B2

// Sensor ultrasónico
const int TRIG = 8;
const int ECHO = 9;

/***** A J U S T E  D E  S E N T I D O S *****/
int LEFT_FWD_DIR = +1;  // pon -1 si tu lado izq está invertido
int RIGHT_FWD_DIR = +1; // pon -1 si tu lado der está invertido

/***** P A R Á M E T R O S *****/
int basePWM = 160;            // velocidad (0–255)
int distanceThresholdCM = 25; // umbral de seguridad
unsigned long stepMs = 150;   // duración de cada paso
bool followLineMode = false;  // modo seguir línea (off por defecto)

/***** M O V I M I E N T O  (IDs) *****/
const uint8_t M_NONE = 0;
const uint8_t M_FWD = 1;
const uint8_t M_BACK = 2;
const uint8_t M_LEFT = 3;
const uint8_t M_RIGHT = 4;

uint8_t activeMotion = M_NONE;
unsigned long motionUntil = 0;

/***** C O M A N D O S  (IDs para switch) *****/
const uint8_t C_NONE = 0;
const uint8_t C_FORWARD = 1;
const uint8_t C_BACK = 2;
const uint8_t C_LEFT = 3;
const uint8_t C_RIGHT = 4;
const uint8_t C_STOP = 5;
const uint8_t C_FOLLOW_ON = 6;

/***** U T I L I D A D E S *****/
String readLineSerial()
{
  if (!Serial.available())
    return "";
  String s = Serial.readStringUntil('\n');
  s.trim();
  s.toUpperCase();
  return s;
}

int readDistanceCM()
{
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long us = pulseIn(ECHO, HIGH, 25000UL);
  if (us == 0)
    return 400;
  return (int)(us * 0.0343 / 2.0);
}

inline void resetMotion()
{
  stopAll();
  activeMotion = M_NONE;
  motionUntil = 0;
}

inline bool pulseExpired(unsigned long now)
{
  return now >= motionUntil;
}

inline bool obstacleAhead(int dist)
{
  return dist <= distanceThresholdCM;
}

/***** M O T O R E S *****/
void driveLeftRaw(int pwm, int dir)
{ // dir: +1 fwd, -1 back, 0 stop
  if (dir > 0)
  {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  }
  else if (dir < 0)
  {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
  }
  else
  {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
  }
  analogWrite(ENA, constrain(abs(pwm), 0, 255));
}
void driveRightRaw(int pwm, int dir)
{
  if (dir > 0)
  {
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  }
  else if (dir < 0)
  {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  }
  else
  {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
  }
  analogWrite(ENB, constrain(abs(pwm), 0, 255));
}
void stopAll()
{
  driveLeftRaw(0, 0);
  driveRightRaw(0, 0);
}

/***** A C C I O N E S *****/
void actionForward()
{
  if (readDistanceCM() <= distanceThresholdCM)
  {
    stopAll();
    return;
  }
  driveLeftRaw(basePWM, LEFT_FWD_DIR);
  driveRightRaw(basePWM, RIGHT_FWD_DIR);
}
void actionBack()
{
  driveLeftRaw(basePWM, -LEFT_FWD_DIR);
  driveRightRaw(basePWM, -RIGHT_FWD_DIR);
}
void actionLeft()
{ // giro en el sitio
  driveLeftRaw(basePWM, -LEFT_FWD_DIR);
  driveRightRaw(basePWM, +RIGHT_FWD_DIR);
}
void actionRight()
{ // giro en el sitio
  driveLeftRaw(basePWM, +LEFT_FWD_DIR);
  driveRightRaw(basePWM, -RIGHT_FWD_DIR);
}

/***** P U L S O  N O  B L O Q U E A N T E *****/
void startPulse(uint8_t m)
{
  if (m == M_FWD && readDistanceCM() <= distanceThresholdCM)
  {
    stopAll();
    activeMotion = M_NONE;
    motionUntil = 0;
    return;
  }
  activeMotion = m;
  motionUntil = millis() + stepMs;

  switch (m)
  {
  case M_FWD:
    actionForward();
    break;
  case M_BACK:
    actionBack();
    break;
  case M_LEFT:
    actionLeft();
    break;
  case M_RIGHT:
    actionRight();
    break;
  default:
    stopAll();
    break;
  }
}

/***** P A R S E O  D E  C O M A N D O S *****/
uint8_t commandId(const String &cmd)
{
  if (cmd == "FORWARD")
    return C_FORWARD;
  if (cmd == "BACK")
    return C_BACK;
  if (cmd == "LEFT")
    return C_LEFT;
  if (cmd == "RIGHT" || cmd == "RIGTH")
    return C_RIGHT; // tolera el typo
  if (cmd == "STOP")
    return C_STOP;
  if (cmd == "FOLLOW_LINE_ON")
    return C_FOLLOW_ON;
  return C_NONE;
}

void handleCommand(const String &cmd)
{
  // Mostrar siempre el comando recibido
  Serial.print(">> COMANDO RECIBIDO: ");
  Serial.println(cmd);
  // 1) Comandos sin parámetro: switch sobre ID
  switch (commandId(cmd))
  {
  case C_FORWARD:
    Serial.println("Avanzando un paso");
    startPulse(M_FWD);
    return;
  case C_BACK:
    Serial.println("Retrocediendo un paso");
    startPulse(M_BACK);
    return;
  case C_LEFT:
    Serial.println("Girando a la izquierda");
    startPulse(M_LEFT);
    return;
  case C_RIGHT:
    Serial.println("Girando a la derecha");
    startPulse(M_RIGHT);
    return;

  case C_STOP:
    Serial.println("STOP: motores detenidos");
    followLineMode = false;
    stopAll();
    activeMotion = M_NONE;
    motionUntil = 0;
    return;

  case C_FOLLOW_ON:
    Serial.println("Modo seguir línea: ACTIVADO");
    followLineMode = true;
    return;

  case C_NONE:
  default:
    // puede ser comando con parámetro
    break;
  }

  // 2) Comandos con parámetro (prefijo + número)
  if (cmd.startsWith("SET_SPEED:"))
  {
    basePWM = constrain(cmd.substring(10).toInt(), 0, 255);
    Serial.print("Nueva velocidad PWM: ");
    Serial.println(basePWM);
  }
  else if (cmd.startsWith("SET_DISTANCE_THRESHOLD:"))
  {
    distanceThresholdCM = constrain(cmd.substring(23).toInt(), 5, 300);
    Serial.print("Nuevo umbral de distancia: ");
    Serial.print(distanceThresholdCM);
    Serial.println(" cm");
  }
  else if (cmd.startsWith("SET_STEP_MS:"))
  {
    stepMs = constrain((unsigned long)cmd.substring(12).toInt(), 20UL, 2000UL);
    Serial.print("Nueva duración de paso: ");
    Serial.print(stepMs);
    Serial.println(" ms");
  }
}

/***** S E T U P *****/
void setup()
{
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  Serial.begin(9600); // HC-05 por defecto
  stopAll();
}

/***** L O O P *****/
void loop()
{
  // 1) Comandos (BT/Serial)
  String cmd = readLineSerial();
  if (cmd.length())
    handleCommand(cmd);

  // 2) Sensado y tiempo (una vez)
  unsigned long now = millis();
  const int dist = readDistanceCM();

  // 3) ¿hay un pulso activo?
  if (activeMotion != M_NONE)
  {
    // safety solo si era avance
    if (activeMotion == M_FWD && obstacleAhead(dist))
    {
      resetMotion();
      return;
    }
    if (pulseExpired(now))
    {
      resetMotion();
      return;
    }
    // aún estamos dentro del pulso → nada más que hacer
    return;
  }

  // 4) sin pulso: ¿seguir línea activo?
  if (!followLineMode)
  {
    stopAll();
    return;
  }

  // 5) seguir línea (placeholder recto con safety)
  if (obstacleAhead(dist))
  {
    stopAll();
    return;
  }

  driveLeftRaw(basePWM, LEFT_FWD_DIR);
  driveRightRaw(basePWM, RIGHT_FWD_DIR);
}