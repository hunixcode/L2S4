SET SQL_MODE = "NO_AUTO_VALUE_ON_ZERO";
START TRANSACTION;
SET time_zone = "+00:00";


/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8mb4 */;

--
-- Base de données : `Genealogy`
--

-- --------------------------------------------------------

--
-- Structure de la table `Personne`
--

CREATE TABLE `Personne` (
  `NomComplet` text NOT NULL,
  `Titres` text DEFAULT NULL,
  `Id` int(11) NOT NULL,
  `Pere` int(11) DEFAULT NULL,
  `Mere` int(11) DEFAULT NULL,
  `Naissance` int(11) NOT NULL,
  `Deces` int(11) DEFAULT NULL,
  `Genre` enum('Homme','Femme') NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Déchargement des données de la table `Personne`
--

INSERT INTO `Personne` (`NomComplet`, `Titres`, `Id`, `Pere`, `Mere`, `Naissance`, `Deces`, `Genre`) VALUES
('Philippe III', 'Roi d’Espagne', 1, NULL, NULL, 1578, 1620, 'Homme'),
('Marguerite d’Autriche Styrie', 'Archiduchesse', 2, NULL, NULL, 1573, 1642, 'Femme'),
('Philippe IV', 'Roi d’Espagne', 3, 1, 2, 1605, 1665, 'Homme'),
('Anne d’Autriche', 'Reine de France et de Navarre (1615-1643)\r\nRégente du Royaume de France (1643-1651)\r\nInfante du Portugal , archiduchesse d’Autriche, princesse de Bourgogne et princesse des Pays-Bas', 4, 1, 2, 1601, 1666, 'Femme'),
('Marie-Anne d’Autriche', 'Impératrice du Saint-Empire,reine de Germanie, de Bohême, de Hongrie et Archiduchesse d’Autriche', 5, 1, 2, 1606, 1646, 'Femme'),
('Charles d’Autriche', NULL, 6, 1, 2, 1607, 1632, 'Homme'),
('Ferdinand d’Autriche', NULL, 7, 1, 5, 1609, 1641, 'Homme'),
('Louis XIII', 'Roi de France et de Navarre', 8, NULL, NULL, 1601, 1715, 'Homme'),
('Elisabeth de France', 'Reine d’Espagne, du Portugal, de Sicile\r\net de Naples, duchesse de Bourgogne, de\r\nMilan, de Brabant, de Luxembourg et de\r\nLimbourg, contesse de Flandre, de Hai-\r\nnaut et comtesse Palatine de Bourgogne', 9, NULL, NULL, 1607, 1632, 'Femme'),
('Marie-Thérèse d’Autriche', 'Reine de France et de Navarre\r\nInfante d’Espagne et du Portugal\r\narchiduchesse d’Autriche', 10, 3, 9, 1660, 1683, 'Femme'),
('Louis XIV', 'Roi de France et de Navarre', 11, 8, 4, 1638, 1715, 'Homme'),
('Louis de France', 'Grand Dauphin', 12, 11, 10, 1661, 1711, 'Homme'),
('Marie-Adélaïde de Savoie', 'Duchesse de Bourgogne, Dauphine de France', 13, NULL, NULL, 1685, 1712, 'Femme'),
('Stanislas Ier', 'Roi élu de Pologne', 14, NULL, NULL, 1677, 1766, 'Homme'),
('Catherine Opalinska', 'Reine de Pologne', 15, NULL, NULL, 1677, 1766, 'Femme'),
('Louis XV', 'Roi de France et de Navarre', 22, 12, 13, 1710, 1774, 'Homme'),
('Marie Leszczinska', 'Reine de France et de Navarre (1725-1768)', 23, 14, 15, 1703, 1768, 'Femme'),
('Anne Leszczinska', NULL, 24, 14, 15, 1699, 1717, 'Femme'),
('Louise - Elisabeth de France', NULL, 25, 22, 23, 1727, 1759, 'Femme'),
('Henriette de France', NULL, 26, 22, 23, 1727, 1752, 'Femme'),
('Marie-Louise de France', NULL, 27, 22, 23, 1728, 1733, 'Femme'),
('Louis de France', NULL, 28, 22, 23, 1729, 1765, 'Homme'),
('Marie-Joseph de Saxe', NULL, 29, NULL, NULL, 1732, 1767, 'Femme'),
('Louis XVI', 'Roi de France et de Navarre', 30, 28, 29, 1754, 1793, 'Homme'),
('Philippe de France', NULL, 31, 22, 23, 1730, 1733, 'Homme'),
('Adélaïde de France', NULL, 32, 22, 23, 1732, 1800, 'Femme'),
('Victoire de France', NULL, 33, 22, 23, 1733, 1799, 'Femme'),
('Sophie de France', NULL, 34, 22, 23, 1734, 1799, 'Femme'),
('Thérèse de France', NULL, 35, 22, 23, 1736, 1744, 'Femme'),
('Louis de France', NULL, 36, 22, 23, 1737, 1787, 'Homme'),
('François Ier', 'Empereur du Saint-Empire', 37, NULL, NULL, 1708, 1765, 'Homme'),
('Marie Thérèse d’Autriche', 'Infante d’Espagne et du Portugal, Archiduchesse d’Autriche', 38, NULL, NULL, 1717, 1780, 'Femme'),
('Marie-Antoinette d’Autriche', 'Reine de France et de Navarre (1774-1791) Archiduchesse d’Autriche, princesse imépriale et princesse royale de Hongrie et de Bohème, Dauphine de France (1755-1792)', 39, 37, 38, 1755, 1793, 'Femme'),
('Marie-Thérèse de France', NULL, 40, 30, 39, 1778, 1851, 'Femme'),
('Louis-Joseph de France', NULL, 41, 30, 39, 1781, 1789, 'Homme'),
('Louis-Charles de France (Louis XVII)', 'Dauphin de France, prince royal', 42, 30, 39, 1785, 1795, 'Homme'),
(' Basculer la table des matières  Sophie de France', NULL, 43, 30, 39, 1786, 1787, 'Femme');

--
-- Index pour les tables déchargées
--

--
-- Index pour la table `Personne`
--
ALTER TABLE `Personne`
  ADD PRIMARY KEY (`Id`),
  ADD UNIQUE KEY `NomUnique` (`NomComplet`,`Naissance`) USING HASH,
  ADD KEY `PereCtr` (`Pere`),
  ADD KEY `MereCtr` (`Mere`);

--
-- AUTO_INCREMENT pour les tables déchargées
--

--
-- AUTO_INCREMENT pour la table `Personne`
--
ALTER TABLE `Personne`
  MODIFY `Id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=44;

--
-- Contraintes pour les tables déchargées
--

--
-- Contraintes pour la table `Personne`
--
ALTER TABLE `Personne`
  ADD CONSTRAINT `MereCtr` FOREIGN KEY (`Mere`) REFERENCES `Personne` (`Id`) ON DELETE SET NULL ON UPDATE NO ACTION,
  ADD CONSTRAINT `PereCtr` FOREIGN KEY (`Pere`) REFERENCES `Personne` (`Id`) ON DELETE SET NULL ON UPDATE NO ACTION;
COMMIT;

/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
