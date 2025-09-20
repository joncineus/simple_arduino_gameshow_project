// This is Day One of Building Something Everyday
// I am trying to build a game show, if you get the correct answer
// It will turn on the the green LED, if you get something wrong
// It will turn on the red LED with the passive buzzer

// The pins that I chose for my piece of code
const int greenPin = 9; 
const int redPin = 8;

const int buzzerPin = 6;

const int numOfQuestions = 5; // Adds as little or as many questions as you want, but you have to update all of the lists

// If the answer is E, that means all of the options are correct, just chose anyone of the options
// All of them are a list of values, the position in the list reflects the question order
String questions[numOfQuestions] = {"What is the closest planet to the sun?", "What is the pi rounded to the nearest hundreth?",
              "Who painted the Mona Lisa?", "Who is the 47th Vice President of The United States?", "How to Dab?"};
char answers[numOfQuestions] = {'A', 'C', 'C', 'B', 'E'};

// Each answer choice is a list of values, each value corresponds in the options list corresponds to the question number/position
String optionA[numOfQuestions] = {"Mercury", "2.72", "Donatello", "Harambe", "You just do it"};
String optionB[numOfQuestions] = {"Venus", "3", "Frida Kahlo", "J.D. Can't Dance", "Just feel the vibes"};
String optionC[numOfQuestions] = {"Saturn", "3.14", "Leonardo Da Vinci", "Thomas Jefferson", "Uggh that is so 2016"};
String optionD[numOfQuestions] = {"Earth", "-67.420", "Raphael", "Chappell Roan", "i DOnT KnOW"};

double numOfCorrect = 0; // This is for the tally

void setup() {
  Serial.begin(9600);
  while(!Serial);
  pinMode(greenPin, OUTPUT);
  pinMode(redPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
}

// Make sure that it reading new input and clearing what was read before
void flushSerialInput() {
  while (Serial.available() > 0) {
    Serial.read();  // discard
  }
}

// Separated this into function to valid the input and clear remaining input
char getAnswer(){
  while(true){ // Loop until we get a valid input
    if(Serial.available() > 0){
      char selectedAnswer = Serial.read();

      if (selectedAnswer == '\n' || selectedAnswer == '\r') {
        // skip newline / carriage return
        continue;
      }

      selectedAnswer = toupper(selectedAnswer);
      Serial.println(selectedAnswer);
    
      if (selectedAnswer == 'A' || selectedAnswer == 'B' || selectedAnswer == 'C' || selectedAnswer == 'D'){
        flushSerialInput(); 
        return selectedAnswer;
      }

      else{
        Serial.println("Please try again with one of these options: A, B, C or D");
      }
    }
    delay(10);
  }
}

void introToGameShow(){
  Serial.println("Welcome to This Fun Gameshow!");
  delay(2000);
  Serial.println("When you get an answer right, the green light will turn on");
  delay(1000);
  digitalWrite(greenPin, HIGH);
  delay(1000);
  digitalWrite(greenPin, LOW);
  Serial.println("When you get an answer wrong, the red light and the buzzer will turn on");
  delay(1000);
  digitalWrite(redPin, HIGH);
  digitalWrite(buzzerPin, HIGH);
  delay(1000);
  digitalWrite(redPin, LOW);
  digitalWrite(buzzerPin, LOW);
  delay(1000);
  Serial.println("So let's play!");
  Serial.println("");
  Serial.println("");
}

void loop() {
  // We will start off with all of the pins being off
  digitalWrite(greenPin, LOW);
  digitalWrite(redPin, LOW);
  digitalWrite(buzzerPin, LOW);

  // Gives the introduction to the GameShow
  introToGameShow();
  for(int i = 0; i < numOfQuestions; i++){
    Serial.print("Question ");
    Serial.println(i+1);
    delay(1000);
    Serial.println(questions[i]);
    delay(1000);
    Serial.print("A: ");
    delay(1000);
    Serial.println(optionA[i]);
    delay(1000);
    Serial.print("B: ");
    delay(1000);
    Serial.println(optionB[i]);
    delay(1000);
    Serial.print("C: ");
    delay(1000);
    Serial.println(optionC[i]);
    delay(1000);
    Serial.print("D: ");
    delay(1000);
    Serial.println(optionD[i]);
    delay(1000);

    Serial.println("Your answer is: ");
    char selectedAnswer = getAnswer();

    if(selectedAnswer == answers[i] || answers[i] == 'E'){
      Serial.println("You're correct!");
      digitalWrite(greenPin, HIGH);
      delay(1000);
      digitalWrite(greenPin, LOW);
      numOfCorrect++;
    }

    else{
      Serial.println("Err .. Wrong! The correct answer is: " + String(answers[i]));
      digitalWrite(redPin, HIGH);
      digitalWrite(buzzerPin, HIGH);
      delay(1000);
      digitalWrite(redPin, LOW);
      digitalWrite(buzzerPin, LOW);
    }

    Serial.println();

  }
  
  double accuracy = numOfCorrect / numOfQuestions;


  if(accuracy >= 0.7){
    Serial.println("Congrats you got " + String((int)numOfCorrect) + "/" + String(numOfQuestions));
  }
  else{
    Serial.println("Womp womp you got " + String((int)numOfCorrect) + "/" + String(numOfQuestions));
  }

  Serial.println();

  numOfCorrect = 0;
 
}
