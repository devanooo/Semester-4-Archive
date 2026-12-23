/*
Tugas Kelompok PBO 2026

Anggota Kelompok : 
An Al Rivaldi		    (24060124120030)
Devano Trestanto		(24060124140149)
Raffie Aditya Akbar	    (24060124130054)	
Saburo Rafqi Hidayat	(24060124140196)
Syuraih Umar Khotthob 	(24060124130092)

*/

import java.util.ArrayList;
import java.util.List;
import java.time.LocalDate;

public class Transaksi implements BisaDibayar {
    /* Atribut */
    private String idTransaksi;
    private Pasien pasien;
    private LocalDate tglPenjualan;
    private List<DetailPenjualan> listDetail;

    /* Method */
    // Konstruktor Tanpa Parameter
    public Transaksi(){
        this.idTransaksi = "";
        this.pasien = new Pasien();
        this.tglPenjualan = LocalDate.now();
        this.listDetail = new ArrayList<>();
    }

    // Konstruktor dengan Parameter
    public Transaksi(String id, Pasien pasien, LocalDate tglJual, List<DetailPenjualan> list) {
        // Assertion
        assert id != null && !id.trim().isEmpty() : "ID Transaksi tidak boleh kosong";

        this.idTransaksi = id;
        this.pasien = pasien;
        this.tglPenjualan = tglJual;
        this.listDetail = list;
    }
    
    // Selektor IdTransaksi
    public String getIdTransaksi(){
        return idTransaksi;
    }

    // Selektor pasien
    public Pasien getPasien(){
        return pasien;
    }

    // Selektor TglPenjualan
    public LocalDate getTglPenjualan(){
        return tglPenjualan;
    }

    // Selektor listDetail
    public List<DetailPenjualan> getListDetail(){
        return listDetail;
    }

    public void tambahItem(Produk p, int jumlah) throws StokHabisException {
        p.kurangiStok(jumlah); 
        
        String idDet = "DET-" + (listDetail.size() + 1);
        DetailPenjualan detail = new DetailPenjualan(idDet, p, jumlah);
        
        this.listDetail.add(detail);
    }

    @Override
    public double hitungTotal() {
        double total = 0;
        for (DetailPenjualan det : listDetail) {
            total += det.getSubTotal();
        }
        return total;
    }

    @Override
    public void printBuktiPembayaran() {
        System.out.println("======= BUKTI PENJUALAN PRODUK =======");
        System.out.println("ID Transaksi : " + idTransaksi); 
        System.out.println("Tanggal      : " + tglPenjualan); 
        System.out.println("Pasien       : " + pasien.getNamaLengkap()); 
        System.out.println("--------------------------------------");
        
        for (DetailPenjualan detail : listDetail) {
            System.out.println(detail.getProduk().getNamaProduk() + 
                            " (" + detail.getJumlah() + " pcs) " +
                            " @Rp" + detail.getHargaSatuan() + 
                            " = Rp" + detail.getSubTotal()); 
        }
        
        System.out.println("--------------------------------------");
        System.out.println("TOTAL AKHIR  : Rp" + hitungTotal()); 
        System.out.println("======================================");
    }
}
