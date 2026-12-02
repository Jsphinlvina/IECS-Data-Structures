import java.util.Scanner;

public class SimpleATM {
   public static void main(String[] args) {
      Scanner scanner = new Scanner(System.in);

      int balance = 1000;
      int transactions = 0;
      int choice;

      do {
         System.out.print("Please select an option (1.Deposit 2.Withdraw 3.Balance 0.Exit): ");
         choice = scanner.nextInt();

         switch (choice) {
            case 1:
               System.out.print("Please enter the deposit amount: ");
               int deposit = scanner.nextInt();
               if (deposit <= 0) {
                  System.out.println("Amount must be greater than 0.");
               } else {
                  balance += deposit;
                  transactions++;
                  System.out.println("Deposit successful. Current balance: " + balance);
               }
               break;
            case 2:
               System.out.print("Please enter the withdrawal amount: ");
               int withdraw = scanner.nextInt();
               if (withdraw <= 0) {
                  System.out.println("Amount must be greater than 0.");
               } else if (withdraw % 100 != 0) {
                  System.out.println("Withdrawal amount must be a multiple of 100.");
               } else if (withdraw > balance) {
                  System.out.println("Insufficient balance. Current balance: " + balance);
               } else {
                  balance -= withdraw;
                  transactions++;
                  System.out.println("Withdrawal successful. Current balance: " + balance);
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
      } while (choice != 0);

      System.out.println("Thank you for using the ATM!");
      System.out.println("Successful transactions: " + transactions);
      System.out.println("Final balance: " + balance);

      scanner.close();
   }
}
