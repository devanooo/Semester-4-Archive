package Apalah;

import java.util.*;
import java.io.*;


class CR_View{
    double getSuhu(){
        //Kamus Lokal
        double Suhu;
        Scanner s;
        String t;
        //Algoritma
        Suhu = 0;
        System.out.println("Masukkan Suhu: ");
        s = new Scanner(System.in);
        t = s.nextLine().toString();
        Suhu = Double.parseDouble(t);
        return Suhu;
    }

    void show(double s){
        System.out.println("Suhu Reamur : " + s);
    }
}

class CR_Model{
    //function koversi(sc:real)
    double konversi(double sc){
        return (sc*0.8);  
    }

}


public class Main {
    public static void main(String[] args) {
        CR_View v;
        //algoritma
        v = new CR_View();
        v.show(25.7);
    }
}
