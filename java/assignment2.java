import java.util.*;
public class assignment2{
    public static void main(String[] args){
        Scanner sc = new Scanner(System.in);
        System.out.println("Enter a paragraph of text:");
        String p = sc.nextLine();
        String[] words = p.toLowerCase().replaceAll("[^a-zA-Z\\s]","").split("\\s+");
        Map<String,Integer> map = new HashMap<>();
        for(String word : words){
            map.put(word,map.getOrDefault(word,0)+1);
        }
        Set<String> set = new HashSet<>();
        for(Map.Entry<String,Integer> entry : map.entrySet()){
            if(entry.getValue()>1){
                set.add(entry.getKey());
            }
        }
        System.out.println("\nWords that appear exactly once:");
        Iterator<Map.Entry<String,Integer>> iterator = map.entrySet().iterator();
        while(iterator.hasNext()){
            Map.Entry<String,Integer> entry = iterator.next();
            if(entry.getValue() == 1){
                System.out.println(entry.getKey());
            }
        }
        System.out.println("\nWords that appear more than once:");
        for(String word : set){
            System.out.println(word);
        }
        sc.close();
    }
}
