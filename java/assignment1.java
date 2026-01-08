import java.util.*;
class InvalidMarksException extends RuntimeException{
    public InvalidMarksException(String message){
        super(message);
    }
}
class StudentGradingSystem{
    public void validateMarks(int marks) throws InvalidMarksException{
        if(marks<0||marks>100){
            throw new InvalidMarksException("Marks must be between 0 and 100.");
        }
    }
}
class InternalAssessment extends StudentGradingSystem{
    public void validateMarks(int marks) throws InvalidMarksException{
        System.out.println("Internal assessment validation");
        super.validateMarks(marks);
    }
}
public class assignment1{
    public static void main(String[] args){
        Scanner sc = new Scanner(System.in);
        InternalAssessment a = new InternalAssessment();
        try{
            System.out.print("Enter marks: ");
            int marks = sc.nextInt();
            a.validateMarks(marks);
            System.out.println("Marks are valid: " + marks);
        }catch(InvalidMarksException e){
            System.out.println("Error: " + e.getMessage());
        }catch(Exception e){
            System.out.println("Invalid input. Please enter an integer.");
        }finally{
            System.out.println("Marks validation completed.");
            sc.close();
        }
    }
}
