INSERT INTO cours(id_cours, danse) values('1','Salsa');
INSERT INTO cours(id_cours, danse) values('2','Salsa');
INSERT INTO cours(id_cours, danse) values('3','Rock');
INSERT INTO cours(id_cours, danse) values('4','Rock');
INSERT INTO cours(id_cours, danse) values('5','Rock');
INSERT INTO cours(id_cours, danse) values('6','Tango');
INSERT INTO cours(id_cours, danse) values('7','Tango');

-- inervenant

INSERT INTO intervenant(id_intervenant, nom) values('1','Rey');
INSERT INTO intervenant(id_intervenant, nom) values('2','Gilles');
INSERT INTO intervenant(id_intervenant, nom) values('3','Denis');
INSERT INTO intervenant(id_intervenant, nom) values('4','Amandine');

-- participant

INSERT INTO participant(id_participant, nom, age, sexe) values('1','Roger',30,'M');
INSERT INTO participant(id_participant, nom, age, sexe) values('2','Melanie',33,'F');
INSERT INTO participant(id_participant, nom, age, sexe) values('3','Suzanne',39,'F');
INSERT INTO participant(id_participant, nom, age, sexe) values('4','Henri',28,'M');

-- Inscription

INSERT INTO inscription(id_cours, id_participant) values('1','1');
INSERT INTO inscription(id_cours, id_participant) values('2','2');
INSERT INTO inscription(id_cours, id_participant) values('2','1');
INSERT INTO inscription(id_cours, id_participant) values('1','4');
INSERT INTO inscription(id_cours, id_participant) values('3','4');
INSERT INTO inscription(id_cours, id_participant) values('4','3');
INSERT INTO inscription(id_cours, id_participant) values('4','2');
INSERT INTO inscription(id_cours, id_participant) values('4','1');
INSERT INTO inscription(id_cours, id_participant) values('5','4');
INSERT INTO inscription(id_cours, id_participant) values('6','4');
INSERT INTO inscription(id_cours, id_participant) values('7','3');
INSERT INTO inscription(id_cours, id_participant) values('6','2');
INSERT INTO inscription(id_cours, id_participant) values('6','1');
INSERT INTO inscription(id_cours, id_participant) values('7','4');
INSERT INTO inscription(id_cours, id_participant) values('6','3');

-- Atelier

INSERT INTO atelier(id_cours, id_intervenant) values('1','1');
INSERT INTO atelier(id_cours, id_intervenant) values('1','2');
INSERT INTO atelier(id_cours, id_intervenant) values('2','1');
INSERT INTO atelier(id_cours, id_intervenant) values('3','4');
INSERT INTO atelier(id_cours, id_intervenant) values('4','4');
INSERT INTO atelier(id_cours, id_intervenant) values('4','3');
INSERT INTO atelier(id_cours, id_intervenant) values('5','2');
INSERT INTO atelier(id_cours, id_intervenant) values('6','1');
INSERT INTO atelier(id_cours, id_intervenant) values('7','4');
INSERT INTO atelier(id_cours, id_intervenant) values('7','3');