/*
Tugas Kelompok PBO 2026

Anggota Kelompok : 
An Al Rivaldi		    (24060124120030)
Devano Trestanto		(24060124140149)
Raffie Aditya Akbar	    (24060124130054)	
Saburo Rafqi Hidayat	(24060124140196)
Syuraih Umar Khotthob 	(24060124130092)

*/

public class DetailPenjualan {
    /* Atribut */
    private String idDetail;
    private Produk produk;
    private int jumlah;
    private double hargaSatuan;
    private double subTotal;
    
    /* Method */
    // Konstruktor tanpa parameter
    public DetailPenjualan() {
        this.idDetail = "";
        this.produk = new Produk();
        this.jumlah = 0;
        this.hargaSatuan = 0.0;
        this.subTotal = 0.0;
    }

    // Konstruktor dengan parameter
    public DetailPenjualan(String id, Produk produk, int jumlah) throws StokHabisException{
        // Assertion
        assert id != null && !id.trim().isEmpty() : "ID Detail tidak boleh kosong";
        
        this.idDetail = id;
        this.produk = produk;
        this.jumlah = jumlah;
        this.hargaSatuan = produk.getHargaProduk();
        produk.kurangiStok(jumlah);
        this.subTotal = jumlah * hargaSatuan;

    }

    // Selektor 
    public String getIdDetail() {
    return idDetail;
}
    public Produk getProduk(){
        return produk;
    }

    public int getJumlah(){
        return jumlah;
    }

    public double getHargaSatuan(){
        return hargaSatuan;
    }

    public double getSubTotal(){
        return subTotal;
    }

    // Mutator
    public void setProduk(Produk prod) { 
        this.produk = prod; 
        this.hargaSatuan = prod.getHargaProduk(); 
        this.subTotal = this.jumlah * this.hargaSatuan; 
    }

    public void setJumlah(int jml) { 
        if (jml > 0) {
            this.jumlah = jml;
            this.subTotal = this.jumlah * this.hargaSatuan; 
        }
    }
}
