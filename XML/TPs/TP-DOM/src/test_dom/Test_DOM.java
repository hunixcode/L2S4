package test_dom;

import java.io.FileInputStream;
import java.io.InputStream;
import java.util.ArrayList;
import javax.xml.parsers.DocumentBuilder;
import javax.xml.parsers.DocumentBuilderFactory;
import org.w3c.dom.*;

import javax.xml.xpath.XPathFactory;
import javax.xml.xpath.XPath;
import javax.xml.xpath.XPathConstants;

public class Test_DOM {

    public static String step = "   ";

    public static void main(String[] args) throws Exception {

        String fileName = "src/test_dom/Marchande_de_Glace_DOM.xml";

        DocumentBuilderFactory dbf = DocumentBuilderFactory.newInstance();

        DocumentBuilder documentBuilder = dbf.newDocumentBuilder();

        InputStream is = new FileInputStream(fileName);

        Document document = documentBuilder.parse(is);

        Test_DOM.printNodes(document.getFirstChild(), "");

        XPathFactory xf = XPathFactory.newInstance();

        XPath xp = xf.newXPath();

        NodeList nl = (NodeList) xp.evaluate("//client[count(ref_allergie) > 1]", document, XPathConstants.NODESET);

        Test_DOM.printNodes(nl, "");
    }

    public static void printNodes(Node aNode, String decalage) {
        System.out.println(decalage + "┌────────────────────────────────┐");
        if (aNode.hasChildNodes()) {

            NodeList nl = aNode.getChildNodes();

            if (nl.getLength() == 1) {

                System.out.println(decalage + "│ " + aNode.getNodeName());

                Test_DOM.printAttributes(aNode, decalage);

                System.out.println(decalage + "│ = " + nl.item(0).getNodeValue());

            } else {

                System.out.println(decalage + "│ " + aNode.getNodeName());

                Test_DOM.printAttributes(aNode, decalage);

                System.out.println(decalage + "│ nb enfants : " + nl.getLength());

            }
            System.out.println(decalage + "│─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─");
            for (int i = 0; i < nl.getLength(); i++) {
                Test_DOM.printNodes(nl.item(i), decalage + Test_DOM.step);
            }

        } else {

            System.out.println(decalage + "│ " + aNode.getNodeName() + " : " + aNode.getNodeValue());

            Test_DOM.printAttributes(aNode, decalage);
        }
        System.out.println(decalage + "└────────────────────────────────┘");
    }

    public static void printNodes(NodeList aNodeList, String decalage) {
        for (int i = 0; i < aNodeList.getLength(); i++) {
            Test_DOM.printNodes(aNodeList.item(i), decalage);
        }
    }

    public static void printAttributes(Node aNode, String decalage) {

        NamedNodeMap nnm = aNode.getAttributes();

        if (nnm != null) {
            for (int i = 0; i < nnm.getLength(); i++) {
                Node attr = nnm.item(i);
                System.out.println(decalage + "│ @" + attr.getNodeName() + " = " + attr.getNodeValue());
            }
        }
    }
}
