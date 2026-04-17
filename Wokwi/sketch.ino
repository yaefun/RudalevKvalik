#include <Wire.h>
#include <LiquidCrystal_I2C.h>


LiquidCrystal_I2C lcd(0x27, 20, 4);

const int buttonPin = 2; 
int randomNumber;      
unsigned long startTime, endTime; 
float executionTime;    

// Рекурсивная функция вычисления числа Фибоначчи
unsigned long fibonacci(int n) {
  if (n <= 1) {
    return n;
  }
  return fibonacci(n - 1) + fibonacci(n - 2);
}

void setup() {
  pinMode(buttonPin, INPUT_PULLUP); // Встроенный подтягивающий резистор
  lcd.init();                     // Инициализация LCD
  lcd.backlight();                // Включение подсветки
  lcd.print("Press button");     // Приветственное сообщение
}

void loop() {
  // Ожидание нажатия кнопки (с антидребезгом)
  if (digitalRead(buttonPin) == LOW) {
    delay(200); // Антидребезг

    // Генерация случайного числа в диапазоне 5–30
    randomNumber = random(5, 31);

    // Вывод случайного числа на первую строку
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Random number: ");
    lcd.print(randomNumber);

    // Замер времени выполнения рекурсивной функции
    startTime = micros();
    unsigned long fibResult = fibonacci(randomNumber);
    endTime = micros();

    // Расчёт времени в секундах (с точностью до 5 знаков после запятой)
    executionTime = (endTime - startTime) / 1000000.0;

    // Вывод времени на вторую строку
    lcd.setCursor(0, 1);
    lcd.print("Time: ");
    lcd.print(executionTime, 5);
    lcd.print(" sec");

    // Вывод числа Фибоначчи на третью строку
    lcd.setCursor(0, 2);
    lcd.print("Fibonacci: ");
    lcd.print(fibResult);

    // Четвёртая строка — дополнительная информация (опционально)
    lcd.setCursor(0, 3);
    lcd.print("n = ");
    lcd.print(randomNumber);

    // Ожидание отпускания кнопки
    while (digitalRead(buttonPin) == LOW);
  }
}

