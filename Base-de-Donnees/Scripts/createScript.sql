CREATE TABLE cours (
    Id_cours VARCHAR(100),
    Danse VARCHAR(50),
    CONSTRAINT pk_cours PRIMARY KEY(Id_cours) 
);
CREATE TABLE intervenant (
    Id_intervenant VARCHAR(100),
    Nom VARCHAR(50),
    CONSTRAINT pk_intervenant PRIMARY KEY(Id_intervenant)
);
CREATE TABLE participant (
    Id_participant VARCHAR(100),
    Nom VARCHAR(50),
    Age NUMERIC,
    Sexe CHAR,
    CONSTRAINT pk_participant PRIMARY KEY(Id_participant),
    CONSTRAINT age_valide CHECK(Age > 18 AND Age < 100)
);
CREATE TABLE inscription (
    Id_cours VARCHAR(100),
    Id_participant VARCHAR(100),
    CONSTRAINT fk_i_cours FOREIGN KEY(Id_cours) REFERENCES cours(Id_cours),
    CONSTRAINT fk_i_participant FOREIGN KEY(Id_participant) REFERENCES participant(Id_participant),
    CONSTRAINT pk_inscription PRIMARY KEY(Id_cours, Id_participant)
);
CREATE TABLE Atelier (
    Id_cours VARCHAR(100),
    Id_intervenant VARCHAR(100),
    CONSTRAINT fk_a_cours FOREIGN KEY(Id_cours) REFERENCES cours(Id_cours),
    CONSTRAINT fk_a_intervenant FOREIGN KEY(Id_intervenant) REFERENCES intervenant(Id_intervenant),
    CONSTRAINT pk_atelier PRIMARY KEY(Id_cours, Id_intervenant)
);