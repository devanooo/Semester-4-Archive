/*
Tugas Kelompok PBO 2026

Anggota Kelompok : 
An Al Rivaldi		    (24060124120030)
Devano Trestanto		(24060124140149)
Raffie Aditya Akbar	    (24060124130054)	
Saburo Rafqi Hidayat	(24060124140196)
Syuraih Umar Khotthob 	(24060124130092)

*/

public class Layanan {
    /* Atribut */
    private String idLayanan;
    private String namaLayanan;
    private String deskripsi;
    private double hargaLayanan;
    
    /* Method */
    // Konstruktor tanpa Parameter
    public Layanan(){
        this.idLayanan = "";
        this.namaLayanan = "";
        this.deskripsi = "";
        this.hargaLayanan = 0.0 ;
    }

    // Konstruktor dengan Parameter
    public Layanan(String id, String nama, String desk, double harga){
        // Assertion
        assert id != null && !id.trim().isEmpty() : "ID Layanan tidak boleh kosong";

        this.idLayanan = id;
        this.namaLayanan = nama;
        this.deskripsi = desk;
        this.hargaLayanan = harga;
    }

    // Selektor idLayanan
    public String getIdLayanan(){
        return idLayanan;
    }

    // Selektor dan Mutator namaLayanan
    public String getNamaLayanan(){
        return namaLayanan;
    }

    public void setNamaLayanan(String nama){
        this.namaLayanan = nama;
    }

    // Selektor dan Mutator deskripsi
    public String getDeskripsi(){
        return deskripsi;
    }

    public void setDeskripsi(String desk){
        this.deskripsi = desk;
    }

    // Selektor dan Mutator hargaLayanan
    public double getHargaLayanan(){
        return hargaLayanan;
    }

    public void setHargaLayanan(double harga){
        this.hargaLayanan = harga;
    }

    public void printInfoLayanan() {
        System.out.println("ID Layanan   : " + getIdLayanan());
        System.out.println("Nama Layanan : " + getNamaLayanan());
        System.out.println("Deskripsi    : " + getDeskripsi());
        System.out.println("Harga        : Rp" + getHargaLayanan());
    }
}


