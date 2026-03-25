create view olderThanThirty as
select * 
from participant
where age > 30
with check option;

delete from participant
where id_participant='5';

insert into olderThanThirty(Id_participant, Nom, age, sexe) values('5','Pierre', 27, 'M');

create view womanPart as
select i.id_cours, i.id_participant, p.nom, p.sexe, c.danse
from inscription i
inner join cours c on c.id_cours=i.id_cours
inner join participant p on p.id_participant=i.id_participant
where p.sexe='F'
group by i.id_cours, i.id_participant, p.nom, p.sexe, c.danse; 