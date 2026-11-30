public class TypeConversionLab {
    public static void main(String[] args) {
        int total = 256;
        int count = 3;

        double integerFirst = total / count;
        double preciseAverage = (double) total / count;

        long widenedTotal = total;
        double score = 87.9;
        int wholeScore = (int) score;

        System.out.println("integerFirst: " + integerFirst);
        System.out.println("preciseAverage: " + preciseAverage);
        System.out.println("widenedTotal: " + widenedTotal);
        System.out.println("wholeScore: " + wholeScore);

        long largeValue = 2_147_483_648L;
        if (largeValue >= Integer.MIN_VALUE && largeValue <= Integer.MAX_VALUE) {
            int convertValue = (int) largeValue;
            System.out.println("Safely converted value: " + convertValue);
        } else {
            System.out.println("LargeValue is outside the int range: " + largeValue);
        }
    }
}
