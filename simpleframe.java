import javax.swing.*;

public class simpleframe {
    public static void main(String[] args) {
        JFrame frame = new JFrame("My App");
       // JPanel panel = new JPanel();
        JLabel label = new JLabel("Hello, World!");
        frame.getContentPane().add(label);
        frame.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        frame.setSize(400, 300);
        frame.setVisible(true);
    }
}