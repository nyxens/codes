import java.util.*;
class Buffer{
    LinkedList<Integer> buffer = new LinkedList<>();
    int c;
    public Buffer(int c){
        this.c = c;
    }
    public synchronized void produce(int item) throws InterruptedException{
        while(buffer.size() == c){
            System.out.println("Buffer is full, Producer is waiting...");
            wait();
        }
        buffer.add(item);
        System.out.println("Produced: " + item);
        notifyAll();
    }
    public synchronized int consume() throws InterruptedException{
        while(buffer.isEmpty()){
            System.out.println("Buffer is empty, Consumer is waiting...");
            wait();
        }
        int item = buffer.removeFirst();
        System.out.println("Consumed: " + item);
        notifyAll();
        return item;
    }
}
class Producer extends Thread{
    Buffer buffer;
    public Producer(Buffer buffer){
        this.buffer = buffer;
    }
    public void run(){
        int item = 0;
        while(true){
            try{
                buffer.produce(++item);
                Thread.sleep(500);
            }catch(InterruptedException e){
                System.out.println(e);
            }
        }
    }
}
class Consumer extends Thread{
    Buffer buffer;
    public Consumer(Buffer buffer){
        this.buffer = buffer;
    }
    public void run(){
        while(true){
            try{
                buffer.consume();
                Thread.sleep(1000);
            }catch(InterruptedException e){
                System.out.println(e);
            }
        }
    }
}
public class assignment3{
    public static void main(String[] args){
        Buffer s = new Buffer(5);
        Producer producer = new Producer(s);
        Consumer consumer = new Consumer(s);
        producer.start();
        consumer.start();
    }
}
