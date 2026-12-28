const int trigPin = 9;
const int echoPin = 10;
const int piezoPin = 8;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(piezoPin, OUTPUT);
}

void loop() {
  // Отправляем короткий ультразвуковой импульс
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Измеряем время возврата эха и переводим в сантиметры
  long duration = pulseIn(echoPin, HIGH);
  int distance = duration * 0.034 / 2;

  // Если объект ближе 100 см, пищим с разной частотой
  if (distance > 0 && distance < 100) {
    // Чем ближе объект, тем выше звук (от 1000 Гц до 200 Гц)
    int freq = map(distance, 2, 100, 1000, 200);
    tone(piezoPin, freq, 100);
  } else {
    noTone(piezoPin); // Иначе тишина
  }

  delay(150); // Небольшая пауза между замерами
}
