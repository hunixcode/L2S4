/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

package test_dom;
// IO
import java.io.FileInputStream;
import java.io.InputStream;
// ArrayLists
import java.util.ArrayList;
// Pour le moteur DOM :
import javax.xml.parsers.DocumentBuilder;
import javax.xml.parsers.DocumentBuilderFactory;
import org.w3c.dom.*;

 //Pour le moteur XPath :
import javax.xml.xpath.XPathFactory; 
import javax.xml.xpath.XPath; 
import javax.xml.xpath.XPathConstants;

// Pour information :
// NodeType 	Named Constant
//  1           ELEMENT_NODE
//  2         	ATTRIBUTE_NODE
//  3           TEXT_NODE
//  4           CDATA_SECTION_NODE
//  5           ENTITY_REFERENCE_NODE
//  6           ENTITY_NODE
//  7         	PROCESSING_INSTRUCTION_NODE
//  8         	COMMENT_NODE
//  9         	DOCUMENT_NODE
// 10         	DOCUMENT_TYPE_NODE
// 11        	DOCUMENT_FRAGMENT_NODE
// 12        	NOTATION_NODE

/**
 *
 * @author jmari
 */
public class Test_DOM {
    
    // Variable statique indiquand de combien décaler l'affichage:
    public static String step = "   ";

    /**
     * @param args the command line arguments
     * @throws java.lang.Exception
     */
    public static void main(String[] args)
            throws Exception {
        
        // Changez le chamin d'accès pour pointer sur le fichier xml :
        String fileName = "monCheminDAcces\\Marchande_de_Glace_DOM.xml";
        
        // Création de la fabrique de constructeur de documents
        
        DocumentBuilderFactory dbf = ; // A completer : Utiliser "DocumentBuilderFactory"
        
        // Création du constructeur de documents
        DocumentBuilder documentBuilder = ; // A completer : Utiliser "dbf"
        
        // Création du flux de données entrantes pour la lecture du document :
        InputStream is = ; //A completer : Utiliser "FileInputStream";
        
        // Construction du document
        Document document = ; // A completer : Utiliser "documentBuilder"
        
        // Afficher le document a partir de la fonction "printNodes" a completer ci dessous:
        Test_DOM.printNodes(document.getFirstChild(), "");
        
        // Exploitation du document avec XPath...
        
        // Creer une nouvelle instance de XPathFactory avec "XPathFactory"
        XPathFactory xf = ; // A completer : Utiliser "XPathFactory"
        
        XPath xp = ; // A completer : Obtenez une XPath a partir de "xf"
        
        // Faites une requète pour obtenir tous les clients qui ont plus d'une allergie
        // à l'aide de "xp.evaluate"
        NodeList nl = (NodeList)xp.evaluate("my_XPath_query_to_change", document, XPathConstants.NODESET);
        
        //Affichez la liste de nodes obetnue a partir de la deuxième fonction à completer:
        Test_DOM.printNodes(nl, "");
    }
    
    // Cette méthode récurssive affiche les élément d'un arbre à partir de sa racine:
    public static void printNodes(Node aNode, String decalage) {
        System.out.println(decalage+    "┌────────────────────────────────┐");
        if (aNode.hasChildNodes()) {
            
            NodeList nl = aNode.getChildNodes();  
            
            if (nl.getLength() == 1) { // si il y a un seul 'enfant'
                
                // A completer (Utilisez 'System.out.println(decalage + "mon_Expression");')
                
                Test_DOM.printAttributes(aNode, decalage);

                // A completer : (Utilisez 'System.out.println(decalage + "mon_Expression");')
                
            } else {
                
                // A completer (Utilisez 'System.out.println(decalage + "mon_Expression");')
                
                Test_DOM.printAttributes(aNode, decalage);
                
                // A completer : (Utilisez 'System.out.println(decalage + "mon_Expression");')
                
            }
            System.out.println(decalage + "│─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─");
            // A completer : (faites une boucle pour afficher les enfants, et augmenter le 
            // décalage de 'Test_DOM.step' au moment de l'appel.
            
            }
        } else { // On a pas d''enfants':
            
            // A completer : (Utilisez 'System.out.println(decalage + "mon_Expression");')
    
            Test_DOM.printAttributes(aNode, decalage);
        }   
        System.out.println(decalage+    "└────────────────────────────────┘");
    }
    // Cette méthode semi-récurssive affiche les éléments et sous-éléments d'une liste de Nodes:
    public static void printNodes(NodeList aNodeList, String decalage) {

        // A completer : (faites une boucle pour afficher les éléments de 
        // la liste, et pour chaque élément il suffit reproduire l'approche 
        // de la fonction précédente. La fonction elle-meme n'est pas récurssive, 
        // mais elle appelle la fonction précédente qui est, elle, récurssive.        

    }

    public static void printAttributes(Node aNode, String decalage) {

        // Obtenez la liste des attributs du 'aNode'.
        NamedNodeMap nnm = ;
        
        // A completer : Si cette liste n'est pas nulle, alors procéder à l'affichage dans une boucle.
        

    }
}
