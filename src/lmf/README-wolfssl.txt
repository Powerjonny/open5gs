OAI UE aktuell mit:
- wolfssl v5.9.1
- konfiguriert mit: ./configure --enable-quic --enable-session-ticket --enable-earlydata --enable-psk --disable-tlsv12

Open5GS aktuell mit:
- wolfssl v5.9.1
- konfiguriert mit: ./configure --disable-tlsv12
	=> Konfiguration wie OAI UE aktuell nicht möglich, da die Einbindung von QUIC Header-Konflikte zwischen OpenSSL (via SBI implementierung)
		 und wolfSSL hervorruft.
