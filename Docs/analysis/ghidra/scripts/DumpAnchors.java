// Script Java para analyzeHeadless: descompila las anclas de TOTALCMD64.EXE
// y exporta el inventario de funciones. Se ejecuta como postScript tras el analysis.
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import java.io.PrintWriter;
import java.nio.file.Files;
import java.nio.file.Paths;
import java.util.Collection;

public class DumpAnchors extends GhidraScript {
    private static final String OUT = "/home/alvarova/Public/00.Personal/RustCommander/Docs/analysis/ghidra";

    private static int count(Collection<?> c) {
        return c == null ? 0 : c.size();
    }

    @Override
    public void run() throws Exception {
        Files.createDirectories(Paths.get(OUT));

        String[] anchors = {
            "0x41a6f0", "0x419860", "0x419dc0", "0x419760", "0x404030",
            "0xa102a0", "0xa95bf0", "0x955670", "0xad3990", "0x83a190",
            "0x87a980", "0x78a380", "0xa5ae30", "0x638bc0", "0x527bc0",
            "0xaa9b10", "0x8533d0", "0x409cf0", "0x410430", "0x410030",
            "0x412d70", "0x410620", "0x8fce90", "0x431630", "0x431920",
            "0x845aa0", "0x929750", "0x8e11b0", "0x929690"
        };

        StringBuilder sb = new StringBuilder();
        sb.append("/* Pseudocodigo Ghidra 12.2 - TOTALCMD64.EXE (Total Commander 11.51 x64) */\n");
        DecompInterface dec = new DecompInterface();
        dec.openProgram(currentProgram);
        for (String hex : anchors) {
            Address addr = currentProgram.getAddressFactory().getAddress(hex);
            Function f = (addr == null) ? null : getFunctionAt(addr);
            sb.append("\n===== ").append(hex);
            if (f == null) {
                sb.append("  [SIN FUNCION en este address]\n");
                continue;
            }
            sb.append("  ").append(f.getName(true))
              .append("  size=").append(f.getBody().getNumAddresses())
              .append("  callers=").append(count(f.getCallingFunctions(monitor)))
              .append("  callees=").append(count(f.getCalledFunctions(monitor))).append(" =====\n");
            DecompileResults r = dec.decompileFunction(f, 300, monitor);
            if (r.decompileCompleted()) {
                sb.append(r.getDecompiledFunction().getC());
            } else {
                sb.append("ERROR: ").append(r.getErrorMessage());
            }
            sb.append('\n');
        }
        try (PrintWriter w = new PrintWriter(OUT + "/decompiled_anchors.c", "UTF-8")) {
            w.print(sb);
        }

        // Inventario completo de funciones detectadas por Ghidra
        FunctionManager fm = currentProgram.getFunctionManager();
        try (PrintWriter w = new PrintWriter(OUT + "/ghidra_functions.csv", "UTF-8")) {
            w.println("address,name,size,callers,callees,signature");
            for (Function f : fm.getFunctions(true)) {
                String sig = f.getSignature().getPrototypeString();
                w.println(f.getEntryPoint().toString() + ",\"" +
                    f.getName(true).replace("\"", "\"\"") + "\"," +
                    f.getBody().getNumAddresses() + "," +
                    count(f.getCallingFunctions(monitor)) + "," +
                    count(f.getCalledFunctions(monitor)) + ",\"" +
                    sig.replace("\"", "\"\"") + "\"");
            }
        }
        println("DumpAnchors OK -> " + OUT);
    }
}
