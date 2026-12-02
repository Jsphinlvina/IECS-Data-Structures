import java.util.Scanner;

public class Hourglass {
   public static void main(String[] args){
      Scanner scanner = new Scanner(System.in);

      System.out.print("Please enter the height of the hourglass (0-10): ");
      int n = scanner.nextInt();

      if (n < 0 || n > 10){
         System.out.println("Invalid input. Please enter a number between 0 and 10.");
      } else {
         // Segita atas
         for (int baris = n; baris >= 1; baris--){
            for (int spasi = 0; spasi  < n - baris; spasi++){
               System.out.print(" ");
            }
            for (int bintang = 0; bintang < 2 * baris - 1; bintang++){
               System.out.print("*");
            }
            System.out.println();
         }

         // Segita bawah
         for (int baris = 2; baris <= n; baris++){
            for (int spasi = 0; spasi  < n - baris; spasi++){
               System.out.print(" ");
            }
            for (int bintang = 0; bintang < 2 * baris - 1; bintang++){
               System.out.print("*");
            }
            System.out.println();
         }
      }
      scanner.close();
   }
}
