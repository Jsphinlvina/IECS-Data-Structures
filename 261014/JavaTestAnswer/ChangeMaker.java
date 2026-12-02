import java.util.Scanner;

public class ChangeMaker {
   public static void main (String[] args){
      Scanner scanner = new Scanner (System.in);

      System.out.print("Please enter the price: ");
      int price = scanner.nextInt();

      System.out.print("Please enter the amount paid: ");
      int amount = scanner.nextInt();

      int change = amount - price;
      String type = "";

      if (amount <= 0){
         System.out.println("Amount must be greater than 0.");
      } else if (amount < price){
         System.out.println("Insufficient amount paid. " + (price - amount) + " short");
      } else if (amount == price){
         System.out.println("Exact amount paid. No change needed.");
      } else {
         System.out.println("Change : $" + change);

         int[] denominations = {1000, 500, 100, 50, 10, 5, 1};
         int remain = change;

         for (int i = 0; remain > 0; i++){
            int billOrCoins = denominations[i];
            // berapa bill atau koin yang dibutuhkan
            int count = remain / billOrCoins; 
            // sisah yang harus dibayarkan
            remain = remain % billOrCoins;
            
            // kalau 0 maka tidak perlu ditampilkan
            if (count > 0){
               if (billOrCoins > 100) {
                  type = "bill";
               } else {
                  type = "coin";
               }
               System.out.println("$" + billOrCoins + " " + type + " x " + count);
            }
         }
         
      }

      scanner.close();
   }
}
