String test = "Hello World! Today it is sunny day."; // .... . .-.. .-.. --- / .-- --- .-. .-.. -.. --..-- / - --- -.. .- -.-- / .. - / .. ... / ... ..- -. -. -.-- / -.. .- -.-- ......

String simbols = "ABCDEFGHIJKLMNOPQRSTUVWXYZ'.,:?-;= !"; // символы которые нужно переводить

String morse[36] = { // морзе символы которые совподают с индексами символов строки simbols
  ".-",
  "-...",
  "-.-.",
  "-..",
  ".",
  "..-.",
  "--.",
  "....",
  "..",
  ".---",
  "-.-",
  ".-..",
  "--",
  "-.",
  "---",
  ".--.",
  "--.-",
  ".-.",
  "...",
  "-",
  "..-",
  "...-",
  ".--",
  "-..-",
  "-.--",
  "--..",
  ".----.",
  "......",
  ".-.-.-",
  "---...",
  "..--..",
  "-....-",
  "-.-.-.",
  "-...-",
  "/",
  "--..--"
};

String fromStringToMorse(String input) { // перевод на слова на морзе
  String output = "";
  simbols.toLowerCase();
  input.toLowerCase();
  for (int i = 0; i < input.length(); i++) {
    if (simbols.indexOf(input[i]) != -1) {
      output += morse[simbols.indexOf(input[i])];
    } else if (input[i] == ' ') {
      output += "/";
    }
    output += " ";
  }
  return output;
}

String fromMorseToChar(String input) { // перевод одног морзе комбинации в символ
  String output = "";
  for (int i = 0; i < 36; i++) {
    if (morse[i].equals(input)) {
      output += simbols[i];
      return output;
    }
  }
  return output;
}

String fromMorseToString(String input) { // из морзе в предложение
  String output = "";
  
  // 1. опрделяем сколько морзе комбинаций
  int counter = 0; 

  for (int i = 0; i < input.length(); i++){
    if (input[i] == ' ') counter++;
  }
  counter++; // последний символ

  //2. создаём массив для морзе комбинаций
  const int length = counter;
  counter = 0;

  String array[length] = {};

  //3. переводим
  for (int i = 0; i < input.length(); i++) {
    if (input[i] != ' ') array[counter] += input[i];
    else {
      output += fromMorseToChar(array[counter]);
      counter++;
    }
  }
  output += fromMorseToChar(array[counter]); // перевод последнего символа

  // 4. возвращаем
  return output;
}

void setup() {
  Serial.begin(9600);
  Serial.println(fromStringToMorse(test));
}

void loop() {
  if (Serial.available()) { 
    test = Serial.readString();
    Serial.println(fromMorseToString(test));
  }
}
