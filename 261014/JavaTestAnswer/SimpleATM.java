import java.util.Scanner;

public class SimpleATM {
   public static void main (String[] args){
      Scanner scanner = new Scanner(System.in);
      int balance = 1000;
      int option;
      int transactionCount = 0;
      
      // do{}while() Jalanin sekali baru dicek
      // while() Cek dulu baru jalanin 

      do {
         System.out.print("Please select an option (1.Deposit 2. Withdraw 3. Balance 0. Exit): ");
         option = scanner.nextInt();

         switch(option){
            case 1:
               System.out.print("Please enter the deposit amount: ");
               int deposit = scanner.nextInt();
               if (deposit <= 0){
                  System.out.println("Amount must be greater than 0.");
               } else{
                  balance += deposit;
                  transactionCount++;
                  System.out.println("Deposit successful. Current balance: " + balance);
               }
               break;
            case 2:
               System.out.print("Please enter the withdraw amount: ");
               int withdraw = scanner.nextInt();
               if (withdraw <= 0){
                  System.out.println("Amount must be greater than 0.");
               } else if (withdraw % 100 != 0){
                  System.out.println("Withdraw amount must be a multiple of 100.");
               } else if (withdraw > balance){
                  System.out.println("Insufficient balance. Current balance: " + balance);
               } else{
                  balance -= withdraw;
                  transactionCount++;
                  System.out.println("Withdraw successful. Current balance: " + balance);
               }
               break;
            case 3:
               System.out.println("Current balance: " + balance);
               break;
            case 0:
               break;
            default:
               System.out.println("Invalid option. Please try again.");
               break;
         }
         
      } while(option != 0);
      System.out.println("Thank you for using the ATM.");
      System.out.println("Successfully transaction: " + transactionCount);
      System.out.println("Final balance: " + balance);

      scanner.close();
   }
}  