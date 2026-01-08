import javax.swing.*;
import java.awt.*;
public class assignment4{
    public static void main(String[] args){
        JFrame frame = new JFrame("User Registration Form");
        frame.setSize(400, 350);
        frame.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);

        JMenuBar menuBar = new JMenuBar();
        JMenu f = new JMenu("File");
        JMenu e = new JMenu("Edit");
        JMenu h = new JMenu("Help");
        f.add(new JMenuItem("New"));
        f.add(new JMenuItem("Open"));
        f.add(new JMenuItem("Save"));
        e.add(new JMenuItem("Undo"));
        e.add(new JMenuItem("Redo"));
        h.add(new JMenuItem("About"));
        menuBar.add(f);
        menuBar.add(e);
        menuBar.add(h);
        frame.setJMenuBar(menuBar);

        JLabel t = new JLabel("User Registration Form",JLabel.CENTER);
        JLabel n = new JLabel("Name:");
        JTextField nf = new JTextField();
        JCheckBox tc = new JCheckBox("Accept Terms and Conditions");
        JLabel cl = new JLabel("Select Country:");
        Choice cc = new Choice();
        cc.add("India");
        cc.add("Canada");
        cc.add("UK");
        cc.add("USA");
        cc.add("Australia");
        JLabel cl1 = new JLabel("Additional Comments:");
        JTextArea ca = new JTextArea(5,20);
        ca.setLineWrap(true);
        ca.setWrapStyleWord(true);
        
        JButton sb = new JButton("Submit");
        sb.addActionListener(ex -> {
                String name = nf.getText();
                boolean isTermsAccepted = tc.isSelected();
                String country = cc.getSelectedItem();
                String comments = ca.getText();
                if(name.isEmpty()){
                    JOptionPane.showMessageDialog(frame,"Please enter your name.");
                }else if(!isTermsAccepted){
                    JOptionPane.showMessageDialog(frame,"You must accept the terms and conditions.");
                }else{
                    JOptionPane.showMessageDialog(frame,"Registration Successful!\nName: " + name + "\nCountry: " + country + "\nComments: " + comments);
                }
        });
        JPanel p = new JPanel();
        p.setLayout(new GridLayout(6,2,10,10));
        p.add(n);
        p.add(nf);
        p.add(tc);
        p.add(new JLabel());
        p.add(cl);
        p.add(cc);
        p.add(cl1);
        p.add(new JScrollPane(ca));
        p.add(new JLabel());
        p.add(sb);
        frame.add(t,BorderLayout.NORTH);
        frame.add(p,BorderLayout.CENTER);
        frame.setVisible(true);
    }
}
