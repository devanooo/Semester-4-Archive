/*
Tugas Kelompok PBO 2026

Anggota Kelompok : 
An Al Rivaldi		    (24060124120030)
Devano Trestanto		(24060124140149)
Raffie Aditya Akbar	    (24060124130054)	
Saburo Rafqi Hidayat	(24060124140196)
Syuraih Umar Khotthob 	(24060124130092)

*/

public class Dokter extends Manusia {
    /* Atribut */
    private String idDokter;
    private String spesialisasi;
    private String jadwalPrak;
    
    /* Method */
    // Konstruktor tanpa Parameter
    public Dokter(){
        super();
        this.idDokter = "";
        this.spesialisasi = "";
        this.jadwalPrak = "";
    }

    // Konstruktor dengan Parameter
    public Dokter(String nama, String no, String almt,
                  String id, String sp, String jadwal){
        super(nama, no, almt);
        // Assertion
        assert id != null && !id.trim().isEmpty() : "ID Dokter tidak boleh kosong";

        this.idDokter = id;
        this.spesialisasi = sp;
        this.jadwalPrak = jadwal;
    }

    // Selektor idDokter
    public String getIdDokter(){
        return idDokter;
    }

    // Selektor dan Mutator spesialisasi
    public String getSpesialisasi(){
        return spesialisasi;
    }

    public void setSpesialisasi(String spesialisasi){
        this.spesialisasi = spesialisasi;
    }

    // Selektor dan Mutator jadwalPrak
    public String getJadwalPrak(){
        return jadwalPrak;
    }

    public void setJadwalPrak(String jadwal){
        this.jadwalPrak = jadwal;
    }

    // Override Method
    @Override 
    public void printInfo(){
        System.out.println("============= DATA DOKTER =============");
        System.out.println("ID Dokter       : " + getIdDokter());
        System.out.println("Nama Lengkap    : " + getNamaLengkap());
        System.out.println("Spesialisasi    : " + getSpesialisasi());
        System.out.println("Nomor Handphone : " + getNoHp());
        System.out.println("Alamat          : " + getAlamat());
        System.out.println("Jadwal Praktik  : " + getJadwalPrak());
    }
}
