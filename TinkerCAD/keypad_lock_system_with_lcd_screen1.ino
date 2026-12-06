#include <Keypad.h>
#include <LiquidCrystal.h>

int digitCount = 1; 	  //Current digits typed in
String passcode = "1234"; //Default passcode
String pass;			  //The passcode the user enters
int remAtts = 4;		  //Remaining attempts
bool isNew = false;		  //Determines whether the passcode the
						  //user enters is to set a new one


//Keypad declaration
const byte numRows = 4;
const byte numCols = 4;

char keyMap[numRows][numCols] =
{
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}   
};

byte rowPins[numRows] = {7, 6, 5, 4};
byte colPins[numCols] = {A5, A4, A3, A2};

Keypad myKeypad = Keypad(makeKeymap(keyMap), rowPins, colPins,
                         numRows, numCols);


//LCD screen declaration
LiquidCrystal lcd(13, 12, 11, 10, 9, 8);


void setup()
{
  lcd.begin(16, 2);
  lcd.print("Passcode: ");
  
  Serial.begin(9600);
}

void loop()
{   
  enterPasscode();
  checkPasscode();
}

//Enter the 4 digit passcode.
//If the user selects(*), clear passcode
//If the user selects(#), set a new passcode
//If the user selects(D), go to home screen
void enterPasscode()
{
  while(digitCount < 5)
  {
    char keyPressed = myKeypad.getKey();
    if(keyPressed != NO_KEY)
    { 
      //CLEAR PASSCODE
      if(keyPressed == '*')
      {
        //Adjust screen for when the user is entering a new passcode
        if(isNew && remAtts > 3)
        {
          lcd.clear();
 	 	  lcd.print("Enter previous");
          lcd.setCursor(0, 1);
  		  lcd.print("passcode: ");
          digitCount = 1;
          pass = "";          
        }
        //If the user is not entering a new passcode
        else
        {
          //Adjust the screen based on remaining attempts
          if(remAtts < 4)
          {
            pass="";
            digitCount = 1;
            lcd.clear();
   			lcd.print("Invalid!   ");
    		lcd.print("(");
    		lcd.print(remAtts);
    		lcd.print(")");
    		lcd.setCursor(0, 1);
    		lcd.print("Try Again: ");
          }
          else
          {
            lcd.clear();
            lcd.print("Passcode: ");
            digitCount = 1;
            pass = "";
          }
        }
      }
      //SET NEW PASSCODE
      else if (keyPressed == '#' && digitCount == 1)
      {
        lcd.clear();
 	    lcd.print("Enter previous");
      	lcd.setCursor(0, 1);
  	  	lcd.print("passcode: ");
      	isNew = true; 
        enterPasscode();
      }
      //GO TO HOME SCREEN
      else if(keyPressed == 'D')
      {
        isNew = false;  		
  		digitCount = 1;
        pass = "";
        lcd.clear();
        lcd.print("Passcode: ");
      }
      //ENTER PASSCODE
      else if(keyPressed != '#' && keyPressed != '*' && keyPressed != 'D')
      {
        lcd.print("*");
        digitCount++;
        pass += keyPressed;
      }   
    }
  }
}

//Check if the passcode is correct
void checkPasscode()
{
  lcd.setCursor(0, 1);
  //Passcode is correct
  if(pass == passcode)
  {
    //If asked to put previous passcode, set a new one
    if(isNew)
    {
      lcd.clear();
      lcd.print("Enter new");
      lcd.setCursor(0, 1);
      lcd.print("passcode: ");
      setNewPasscode();
    }
    //Normal procedure
    else
    {
      lcd.clear();
      lcd.print("Success!");
      digitCount = 1;
      pass = "";
      remAtts = 4;
      delay(3000);

      lcd.clear();
      lcd.print("Passcode: ");
    }
  }
  //Passcode is incorrect. For each failed attempt, take one away
  //up to 4 times
  else
  {
    digitCount = 1;
    pass = "";
    remAtts--;
    lcd.clear();
    lcd.print("Invalid!   ");
    lcd.print("(");
    lcd.print(remAtts);
    lcd.print(")");
    lcd.setCursor(0, 1);
    lcd.print("Try Again: ");
    
    //If there are 4 failed attempts, lock down the system
    if (remAtts < 1)
    {
      systemLockDown();
    }
  } 
}

//Set a new passcode
void setNewPasscode()
{
  int dgtCount = 1;
  String passTemp;
  
  while(dgtCount<5)
  {
    char keyPressed = myKeypad.getKey();
    if(keyPressed != NO_KEY)
    {
      //Clear passcode
      if(keyPressed == '*')
      {
        lcd.clear();
        lcd.print("Enter new");
        lcd.setCursor(0, 1);
        lcd.print("passcode: ");
        dgtCount = 1;
        passTemp = "";
      }
      //Go to home screen
      else if(keyPressed == 'D')
      {
        isNew = false;
  		remAtts = 4;
  		digitCount = 1;
        dgtCount = 5;
        pass = "";
        lcd.clear();
        lcd.print("Passcode: ");
      }
      //Enter new passcode
      else if(keyPressed != '#' && keyPressed != '*' && keyPressed != 'D')
      {  
        lcd.print("*");
        dgtCount++;
        passTemp += keyPressed;
        Serial.println(dgtCount);    

        if(dgtCount == 5)
        {
          //Check if the user put the old passcode as the new passcode
          //If they have, inform them
          if(passTemp == passcode)
          {
            lcd.clear();
            lcd.print("Already using");
            lcd.setCursor(0, 1);
            lcd.print("this passcode");
            delay(3000);
            lcd.clear();
        	lcd.print("Enter new");
        	lcd.setCursor(0, 1);
        	lcd.print("passcode: ");
        	dgtCount = 1;
        	passTemp = "";
          }
          //If they haven't, set the new passcode
          else
          {
            passcode = passTemp;
            lcd.clear();
            lcd.print("New passcode set!");          
            isNew = false;          
            pass = "";
            digitCount = 1;
            remAtts = 4;
            delay(3000);
            lcd.clear();
            lcd.print("Passcode: ");
          }
        }
      }
    }
  }
}

//Lock down the system for 30seconds after 4 consecutive 
//failed attempts
void systemLockDown()
{
  lcd.clear();
  for(int seconds=30;seconds>=0;seconds--)
  {
    lcd.print("System locked.");
    lcd.setCursor(0, 1);
    lcd.print("Try again in ");  
    lcd.print(seconds);    
    lcd.print("s ");    
    delay(1000);
  }
  //System reset
  isNew = false;
  remAtts = 3;
  lcd.clear();
  lcd.print("Passcode :");
}


