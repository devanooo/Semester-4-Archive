/*
Tugas Kelompok PBO 2026

Anggota Kelompok : 
An Al Rivaldi		    (24060124120030)
Devano Trestanto		(24060124140149)
Raffie Aditya Akbar	    (24060124130054)	
Saburo Rafqi Hidayat	(24060124140196)
Syuraih Umar Khotthob 	(24060124130092)

*/

public class Produk {
    /* Atribut */
    private String idProduk;
    private String namaProduk;
    private String kategori;
    private int stok;
    private double hargaProduk;
    
    /* Method */
    // Konstruktor tanpa parameter
    public Produk(){
        this.idProduk = "";
        this.namaProduk = "";
        this.kategori = "";
        this.stok = 0;
        this.hargaProduk = 0.0;
    }

    // Konstruktor dengan Parameter
    public Produk(String id, String nama, String kat, int stok, double hrgProd){
        // Assertion
        assert id != null && !id.trim().isEmpty() : "ID Produk tidak boleh kosong";

        this.idProduk = id;
        this.namaProduk = nama;
        this.kategori = kat;
        this.stok = stok;
        this.hargaProduk = hrgProd;
    }

    // Selektor idProduk
    public String getIdProduk(){
        return idProduk;
    }

    // Selektor dan Mutator namaProduk
    public String getNamaProduk(){
        return namaProduk;
    }

    public void setNamaProduk(String nm){
        this.namaProduk = nm;
    }

    // Selektor dan Mutator Kategori
    public String getKategori(){
        return kategori;
    }

    public void setKategori(String kat){
        this.kategori = kat;
    }

    // Selektor dan Mutator stok
    public int getStok(){
        return stok;
    }

    public void setStok(int jumlahStok){
        if (jumlahStok < 0){
            throw new IllegalArgumentException("Stok tidak boleh negatif");
        }
        this.stok = jumlahStok;
    }

    // Selektor dan Mutator hargaProduk
    public double getHargaProduk(){
        return hargaProduk;
    }

    public void setHargaProduk(double hrg){
        this.hargaProduk = hrg;
    }

    public void kurangiStok(int jumlah) throws StokHabisException {
        if (jumlah > this.stok) {
            throw new StokHabisException("Stok " + this.namaProduk + " tidak mencukupi. Tersedia: " + this.stok + ", diminta: " + jumlah);
        }
        setStok(this.stok - jumlah);
    }

    public void tambahStok(int jumlah){
        if (jumlah > 0){
            setStok(this.stok + jumlah);
        }
    }

    public boolean isStokMenipis(){
        return this.stok < 5;
    }
}
