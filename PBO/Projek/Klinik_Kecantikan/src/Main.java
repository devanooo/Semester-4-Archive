/*
Tugas Kelompok PBO 2026

Anggota Kelompok : 
An Al Rivaldi		    (24060124120030)
Devano Trestanto		(24060124140149)
Raffie Aditya Akbar	    (24060124130054)	
Saburo Rafqi Hidayat	(24060124140196)
Syuraih Umar Khotthob 	(24060124130092)

*/

import java.time.LocalDate;
import java.util.ArrayList;

public class Main {
    public static void main(String[] args) {
        // Dokter
        Dokter d1 = new Dokter("Dr. Umar", "082297762025", "Jl. Condet", "D100", "spKK", "Senin(16.00 - 19.00), Kamis(08.00 - 11.00)");
        Dokter d2 = new Dokter("Dr. Adit", "08229776123", "Jl. Jakarta Timur", "D101", "spKK", "Rabu(17.00 - 20.00), Jumat(13.00 - 16.00)");

        // Pasien
        Pasien p1 = new Pasien("An Al", "081232451245", "Pangkalan Bun", "P01", LocalDate.of(1923, 3, 12), "L");
        Pasien p2 = new Pasien("Saburo", "08123245323", "Kebon Jeruk", "P02", LocalDate.of(1920, 2, 2), "L");
        
        // Layanan
        Layanan l1 = new Layanan("L001", "Facial", "Perawatan Wajah", 350000);
        Layanan l2 = new Layanan("L002", "Suntik Putih", "Perawatan suntik putih", 2500000);

        // Produk
        Produk pr1 = new Produk("PR001", "Facial Wash", "Skincare", 3, 45000);
        
        System.out.println("====Data====");

        System.out.println("Dokter : ");
        d1.printInfo();
        d2.printInfo();

        System.out.println("=======================");
        System.out.println("Pasien : ");
        p1.printInfo();
        p2.printInfo();
        
        System.out.println("=======================");
        System.out.println("Layanan : ");
        l1.printInfoLayanan();
        l2.printInfoLayanan();
        
        
        System.out.println("\nAsumsi: Stok produk 3 P1 membeli 3 produk, P2 membeli 2 produk sehingga pada transaksi P2 terdapat error");
        System.out.println("\n");
        try{

            // P1

            ArrayList<DetailPenjualan> list1 = new ArrayList<>();
            list1.add(new DetailPenjualan("DP001", pr1, 2));
            
            Reservasi r1 = new Reservasi("R001", p1, d2, l2, "SELESAI", "Kurang putih, Kontrol 2 minggu lagi");
            Transaksi t1 = new Transaksi("TR001", p1, LocalDate.now(), list1);

            System.out.println("====Data Transaksi====");
            System.out.println("====P1===");
            System.out.println("--Reservasi--");
            r1.printBuktiPembayaran();
            System.out.println("--Transaksi--");
            t1.printBuktiPembayaran();
            
        }
        catch(ReservasiTidakValidException e){
            System.out.println("Error Reservasi : " + e.getMessage());
        }
        catch(StokHabisException e){
            System.out.println("Error Stok Produk : " + e.getMessage());
        }

        System.out.println("\n");
        System.out.println("====P2===");
        try{
            
            //  P2
            ArrayList<DetailPenjualan> list2 = new ArrayList<>();
            list2.add(new DetailPenjualan("DP002", pr1, 3));

            Reservasi r2 = new Reservasi("R002", p2, d1, l1, "SELESAI", "Agak bopeng, Kontrol 2 hari lagi");
            Transaksi t2 = new Transaksi("TR002", p2, LocalDate.now(), list2);

            System.out.println("====P2===");
            System.out.println("--Reservasi--");
            r2.printBuktiPembayaran();
            System.out.println("--Transaksi--");
            t2.printBuktiPembayaran();
            
        }
        catch(ReservasiTidakValidException e){
            System.out.println("Error Reservasi : " + e.getMessage());
        }
        catch(StokHabisException e){
            System.out.println("Error Stok Produk : " + e.getMessage());
        }
    }
}