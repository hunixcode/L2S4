package xmltopdf;

import java.io.BufferedOutputStream;
import java.io.File;
import java.io.FileOutputStream;
import java.io.OutputStream;
import javax.xml.transform.Result;
import javax.xml.transform.Source;
import javax.xml.transform.Transformer;
import javax.xml.transform.TransformerFactory;
import javax.xml.transform.sax.SAXResult;
import javax.xml.transform.stream.StreamSource;
import org.apache.fop.apps.Fop;
import org.apache.fop.apps.FopFactory;
import org.apache.fop.apps.MimeConstants;

public class XMLtoPDF {

    public static void main(String[] args) throws Exception {

        File foFile  = new File("test.fo");
        File pdfFile = new File("test.pdf");

        FopFactory fopFactory = FopFactory.newInstance(new File(".").toURI());

        OutputStream out = new BufferedOutputStream(new FileOutputStream(pdfFile));

        try {
            Fop fop = fopFactory.newFop(MimeConstants.MIME_PDF, out);

            Transformer transformer = TransformerFactory.newInstance().newTransformer();

            Source src = new StreamSource(foFile);
            Result res = new SAXResult(fop.getDefaultHandler());

            transformer.transform(src, res);
        } finally {
            out.close();
        }

        System.out.println("PDF généré : " + pdfFile.getAbsolutePath());
    }
}
