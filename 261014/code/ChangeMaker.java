import java.util.Scanner;

public class ChangeMaker {
   public static void main(String[] args) {
      Scanner scanner = new Scanner(System.in);

      System.out.print("Please enter the price: ");
      int price = scanner.nextInt();
      System.out.print("Please enter the amount paid: ");
      int paid = scanner.nextInt();

      String type = "";

      if (price <= 0 || paid <= 0) {
         System.out.println("Amount must be greater than 0.");
      } else if (paid < price) {
         System.out.println("Insufficient payment. $" + (price - paid) + " short.");
      } else if (paid == price) {
         System.out.println("Exact amount paid. No change needed.");
      } else {
         int change = paid - price;
         System.out.println("Change: $" + change);

         int[] denominations = {100, 50, 20, 10, 5, 1}; 
         int remaining = change;

         for (int i = 0; i < denominations.length && remaining > 0; i++) {
            int value = denominations[i];
            int count = remaining / value;
            remaining = remaining % value;

            if (count > 0) {
               if (value >= 100){
                  type = "bill";
               } else {
                  type = "coin";
               }
               System.out.println("$" + value + " " + type + " x " + count);
            }
         }
      }

      scanner.close();
   }
}
