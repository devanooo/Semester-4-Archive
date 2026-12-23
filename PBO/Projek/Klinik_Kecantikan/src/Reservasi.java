/*
Tugas Kelompok PBO 2026

Anggota Kelompok : 
An Al Rivaldi		    (24060124120030)
Devano Trestanto		(24060124140149)
Raffie Aditya Akbar	    (24060124130054)	
Saburo Rafqi Hidayat	(24060124140196)
Syuraih Umar Khotthob 	(24060124130092)

*/

public class Reservasi implements BisaDibayar{
    /* Atribut */
    private String idReservasi;
    private Pasien pasien;
    private Dokter dokter;
    private Layanan layanan;
    private String status;
    private String catatan;

    /* Method */
    // Konstruktor tanpa parameter
    public Reservasi(){
        this.idReservasi = "";
        this.pasien = new Pasien();
        this.dokter = new Dokter();
        this.layanan = new Layanan();
        this.status = "";
        this.catatan = "";
    }

    // Konstruktor dengan Parameter
    public Reservasi(String id, Pasien pasien, Dokter dokter, 
                     Layanan layanan, String status, String catatan) throws ReservasiTidakValidException{
        // Assertion
        assert id != null && !id.trim().isEmpty() : "ID Reservasi tidak boleh kosong";
        
        // Exception
        if (pasien == null || dokter == null || layanan == null) {
            throw new ReservasiTidakValidException("Data reservasi tidak lengkap!");
        }

        this.idReservasi = id;
        this.pasien = pasien;
        this.dokter = dokter;
        this.layanan = layanan;
        this.status = status;
        this.catatan = catatan;
    }

    // Selektor idReservasi
    public String getIdReservasi(){
        return idReservasi;
    }

    // Selektor dan Mutator status
    public String getStatus(){
        return status;
    }

    public void setStatus(String st){
        this.status = st;
    }

    // Selektor dan Mutator catatan
    public String getCatatan(){
        return catatan;
    }

    public void setCatatan(String note){
        this.catatan = note;
    }

    public void selesaikan() throws ReservasiTidakValidException {
        if (!this.status.equals("Terjadwal")) {
            throw new ReservasiTidakValidException("Reservasi " + idReservasi + " tidak bisa diselesaikan karena statusnya " + status);
        }
        this.status = "Selesai"; 
    }

    public void batalkan() throws ReservasiTidakValidException {
        if (this.status.equals("Selesai")) {
            throw new ReservasiTidakValidException("Reservasi yang sudah Selesai tidak bisa dibatalkan"); 
        }
        this.status = "Batal";
    }

    @Override
    public double hitungTotal() {
        return layanan.getHargaLayanan(); 
    }

    @Override
    public void printBuktiPembayaran() {
        System.out.println("======= BUKTI RESERVASI =======");
        System.out.println("ID Reservasi : " + getIdReservasi());
        System.out.println("Pasien       : " + pasien.getNamaLengkap());
        System.out.println("Dokter       : " + dokter.getNamaLengkap());
        System.out.println("Layanan      : " + layanan.getNamaLayanan());
        System.out.println("Status       : " + getStatus());
        System.out.println("Catatan      : " + getCatatan());
        System.out.println("-------------------------------");
        System.out.println("TOTAL BIAYA  : Rp" + hitungTotal());
        System.out.println("===============================");
    }
}
