import java.util.Scanner;

public class NameCard {
   public static void main (String[] args){
      Scanner scanner = new Scanner(System.in);

      System.out.print("Please enter your name: ");
      String name = scanner.nextLine();

      // trim() untuk menghapus spasi di awal dan akhir, split
      // ("\\s+") untuk memisahkan kata berdasarkan spasi
      String[] nameParts = name.trim().split("\\s+");
      // [jOhn, ronald, tolKIEN]
      //  0       1       2

      // StringBuilder untuk menyimpan hasil format nama
      StringBuilder formatted = new StringBuilder();
      String formatted2 = "";
      StringBuilder initial = new StringBuilder();
      String initial2 = "";
      String longest = "";
      
      // .length untuk menghitung isi panjang array
      for (int i = 0; i < nameParts.length; i++) {
         String word = nameParts[i];
      
         // substring(awal, jumlah huruf) untuk mengambil huruf yang dinginkan, tapi kalau hanya satu angka (contoh substring(0)) maka akan mengambil dari index 0 sampai akhir
         String fixed = word.substring(0,1).toUpperCase() + word.substring(1).toLowerCase();

         // append() untuk menambahkan string ke StringBuilder
         if (i > 0){
            formatted.append(" ");
            formatted2 += " ";
         }
         formatted.append(fixed);
         formatted2 += fixed;

         // untuk mengambil inisial
         // charAt(0) untuk mengambil huruf pertama dari string
         initial.append(fixed.charAt(0)).append(".");
         initial2 += fixed.charAt(0) + ".";

         // huruf terpanjang
         if (fixed.length() > longest.length()) {
            longest = fixed;
         }
      }

      System.out.println("Formatted name: " + formatted);
      System.out.println("Initials: " + initial);
      System.out.println("Longest word: " + longest + " (" + longest.length() + " letters)");

      System.out.println("");
      System.out.println("Formatted name (String): " + formatted2); 
      System.out.println("Initials (String): " + initial2);

      scanner.close();
   }
}
