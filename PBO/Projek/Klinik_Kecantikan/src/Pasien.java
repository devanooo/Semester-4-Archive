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

public class Pasien extends Manusia {
    /* Atribut */
    private String idPasien;
    private LocalDate tglLahir;
    private String jenisKelamin;

    /* Method */
    // Konstruktor tanpa Parameter
    public Pasien(){
        super();
        this.idPasien = "";
        this.tglLahir = LocalDate.now();
        this.jenisKelamin = "";
    } 

    // Konstruktor dengan Parameter
    public Pasien(String nama, String no, String almt,
                  String id, LocalDate tgl, String jk){
        super(nama, no, almt);

        // Assertion
        assert id != null && !id.trim().isEmpty() : "ID Pasien tidak boleh kosong";

        this.idPasien = id;
        this.tglLahir = tgl;
        this.jenisKelamin = jk;
    }

    // Selektor idPasien
    public String getIdPasien(){
        return idPasien;
    }

    // Selektor tglLahir
    public LocalDate getTglLahir(){
        return tglLahir;
    }

    // Selektor dan Mutator jenisKelamin
    public String getJenisKelamin(){
        return jenisKelamin;
    }

    public void setJenisKelamin(String jk){
        if (!"Pria".equalsIgnoreCase(jk) && !"Wanita".equalsIgnoreCase(jk)) {
            throw new IllegalArgumentException("Jenis kelamin harus Pria/Wanita");
        }
        this.jenisKelamin = jk;
    }

    // Override Method
    @Override
    public void printInfo(){
        System.out.println("============= DATA PASIEN =============");
        System.out.println("ID Pasien       : " + getIdPasien());
        System.out.println("Nama Lengkap    : " + getNamaLengkap());
        System.out.println("Tanggal Lahir   : " + getTglLahir());
        System.out.println("Jenis Kelamin   : " + getJenisKelamin());
        System.out.println("Nomor Handphone : " + getNoHp());
        System.out.println("Alamat          : " + getAlamat());
    }
}
