public class StringProcessor {
    public static void main(String[] args) {
        String rawName = " Amy Chen ";
        String confirmation = " YES ";
        String subjects = "Chinese,English,Mathematics";

        String cleanName = rawName.trim();
        System.out.println("Clean Name: " + cleanName);
        System.out.println("Length: " + cleanName.length());

        if(!cleanName.isEmpty()){
            System.out.println("First: " + cleanName.charAt(0));
            System.out.println("Last: " + cleanName.charAt(cleanName.length()-1));
        }else{
            System.out.println("The name is empty.");
        }

        if(cleanName.length() >= 3){
            System.out.println("First three char: " + cleanName.substring(0,3));
        } else {
            System.out.println("This name is shorter than three chars.");
        }

        String replacedName = cleanName.replace("Amy" , "May");
        System.out.println("Original Name: " + cleanName);
        System.out.println("Replaced Name: " + replacedName);

        String cleanConfirmation = confirmation.trim();
        boolean isConfirmed = cleanConfirmation.equalsIgnoreCase("yes");
        System.out.println("Confirmed: " + isConfirmed);

        String[] subjectList = subjects.split(",");
        for (String subject: subjectList){
            System.out.println(subject);
        }
    }
}
