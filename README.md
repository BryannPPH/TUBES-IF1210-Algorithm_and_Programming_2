# IF2110-Tubes-01

# 📝 Description

Proyek ini merupakan tugas besar mata kuliah **Algoritma dan Pemrograman 2 (IF1210)** di Institut Teknologi Bandung (ITB). Aplikasi ini mensimulasikan platform *SubGroddit* dengan berbagai fitur seperti manajemen user, posting, komentar, voting, subgroddit, hingga rekomendasi teman.

# Authors

| Nama                           | NIM      |
| ------------------------------ | -------- |
| Bryan Pratama Putra Hendra     | 13524067 |
| Hakam Avicena Mustain          | 13524075 |
| Fahd Muhammad Zahid            | 13524078 |
| Muhammad Akmal                 | 13524099 |
| Nicholas Luis Chandra          | 13524105 |

# ⚙️ Project Structure
```  
├── .github
│   └── .keep
│
├── data                          # Sample input data
│   ├── sample1
│   └── sample2
│
├── doc
│   └── IF2110_LaporanTB_K02-G.pdf
│
├── include                       # Header files (interfaces)
│   ├── adt                       # Abstract Data Types
│   │   ├── boolean.h
│   │   ├── comment.h
│   │   ├── heap.h
│   │   ├── linked_list.h
│   │   ├── mesin_karakter.h
│   │   ├── mesin_kata.h
│   │   ├── post.h
│   │   ├── social.h
│   │   ├── subgroddit.h
│   │   ├── time_stamp.h
│   │   ├── trie.h
│   │   ├── user.h
│   │   └── voting.h
│   │
│   ├── core                      # Handler logic (business rules)
│   │   ├── auth_handler.h
│   │   ├── comment_handler.h
│   │   ├── feed_handler.h
│   │   ├── post_handler.h
│   │   ├── recommendation_handler.h
│   │   ├── search_handler.h
│   │   ├── social_handler.h
│   │   ├── subgroddit_handler.h
│   │   └── vote_handler.h
│   │
│   └── utils                     # Utility helpers
│       ├── app.h
│       ├── cli_parser.h
│       ├── color.h
│       ├── csv_parser.h
│       ├── load.h
│       ├── save.h
│       ├── security.h
│       ├── string_utils.h
│       └── user_interface.h
│
├── src                           # Source code (implementations)
│   ├── adt
│   │   ├── comment.c
│   │   ├── heap.c
│   │   ├── linked_list.c
│   │   ├── mesin_karakter.c
│   │   ├── mesin_kata.c
│   │   ├── post.c
│   │   ├── social.c
│   │   ├── subgroddit.c
│   │   ├── time_stamp.c
│   │   ├── trie.c
│   │   ├── user.c
│   │   └── voting.c
│   │
│   ├── core
│   │   ├── auth_handler.c
│   │   ├── comment_handler.c
│   │   ├── feed_handler.c
│   │   ├── post_handler.c
│   │   ├── recommendation_handler.c
│   │   ├── search_handler.c
│   │   ├── social_handler.c
│   │   ├── subgroddit_handler.c
│   │   └── vote_handler.c
│   │
│   └── utils
│       ├── app.c
│       ├── cli_parser.c
│       ├── csv_parser.c
│       ├── load.c
│       ├── save.c
│       ├── security.c
│       ├── string_utils.c
│       └── user_interface.c
│
├── main.c                        # Entry point
├── .gitignore
├── Makefile
├── README.md      
└── .DS_Store

```

# Requirements

Program ini dirancang untuk dapat dikompilasi dengan spesifikasi berikut.

- **Compiler C** (Untuk program ini, dirancangkan untuk dapat dikompilasi menggunakan GCC)
- **Windows Subsystem for Linux (WSL 2)** atau **Unix-based OS** lainnya.

Untuk menggunakan WSL untuk compilation, pastikan anda sudah install package-package essential.

```
make --version
gcc --version
```

Jika belum, update list package dan install package essential.

```bash
sudo apt update
sudo apt install build-essential
sudo apt install make gcc
sudo apt-get upgrade
```

# Installation

1. Clone repository ke dalam suatu folder dan masuk ke folder project.

```bash
git clone https://github.com/Labpro-22/if2110-tubes-2025-k02-g-1.git
cd if2110-tubes-2025-k02-g-1
```

2. Bersihkan directory build sebelum compile.

```bash
make clean
```

3. Jalankan program dengan salah satu folder dalam /data.

```bash
make run
```

\*contoh: jalankan dengan folder /sample1

# Usage

Untuk menjalankan program, masukkan input dengan format yang valid seperti pada spesifikasi.

# Groddit — Features Overview

Dokumentasi fitur utama yang tersedia dalam aplikasi Groddit.  
Semua perintah CLI telah dikelompokkan berdasarkan kategori fungsional.

---

## 👤 User Management
Fitur untuk mengelola akun dan sesi pengguna.

- **Register** — Mendaftar sebagai user baru.
- **Login** — Masuk ke akun yang sudah terdaftar.
- **Logout** — Keluar dari sesi pengguna.
- **Quit** — Menutup aplikasi dengan aman.
- **Save** — Menyimpan seluruh state aplikasi ke file.
- **Load** — Memuat ulang state aplikasi dari file.
- **Search User** — Mencari user berdasarkan nama/pola.

---

## 📝 Post Management
Fitur terkait pembuatan, pengelolaan, dan eksplorasi postingan.

- **POST** — Membuat postingan baru.
- **VIEW_POST [POST_ID]** — Melihat tampilan penuh dari sebuah postingan.
- **DELETE_POST [POST_ID]** — Menghapus postingan (hanya jika milik sendiri).
- **SEARCH_POST** — Menemukan posting berdasarkan kata kunci tertentu.

---

## 💬 Comment System
Fitur untuk memberikan opini, diskusi, dan interaksi melalui komentar.

- **COMMENT <POST_ID> <COMMENT_ID>**  
  Menambahkan komentar ke post atau membalas komentar tertentu.
- **DELETE_COMMENT <POST_ID> <COMMENT_ID>**  
  Menghapus komentar milik sendiri.

---

## ⬆️ Voting System
Fitur untuk memberikan suara pada post atau komentar.

### Post Voting
- **UPVOTE_POST** — Memberikan suara positif.
- **DOWNVOTE_POST** — Memberikan suara negatif.
- **UNDO_VOTE_POST** — Membatalkan vote sebelumnya.

### Comment Voting
- **UPVOTE_COMMENT** — Upvote pada komentar.
- **DOWNVOTE_COMMENT** — Downvote pada komentar.
- **UNDO_VOTE_COMMENT** — Membatalkan vote pada komentar.

---

## 🗂️ Subgroddit Management
Fitur yang berkaitan dengan komunitas/subforum (mirip subreddit).

- **CREATE_SUBGRODDIT [NAME]** — Membuat subgroddit baru.
- **VIEW_SUBGRODDIT <NAME> <MODE> <ORDER>**  
  Melihat isi subgroddit berdasarkan mode (mis. *top*, *new*) dan pengurutan.
- **SEARCH_SUBGRODDIT** — Mencari komunitas berdasarkan nama.

---

## 👥 Social Features
Fitur untuk koneksi antar pengguna, mirip sistem pertemanan/followers.

- **FOLLOW** — Mengikuti pengguna lain.
- **UNFOLLOW** — Berhenti mengikuti pengguna.
- **FOLLOWERS** — Menampilkan daftar pengikut (followers).
- **FOLLOWING** — Menampilkan daftar akun yang diikuti.

---
##
