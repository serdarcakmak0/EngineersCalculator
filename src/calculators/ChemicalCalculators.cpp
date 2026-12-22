#include "ChemicalCalculators.h"
#include "CalculatorRegistry.h"

static constexpr double kGasR = 8.314462618; // J / (mol·K)

void registerChemicalCalculators(CalculatorRegistry& registry) {
    // 1. Ideal Gas Law (PV = nRT)
    {
        CalculatorSpec spec;
        spec.id = QStringLiteral("chem_ideal_gas");
        spec.category = EngineeringCategory::Chemical;
        spec.name = { "Ideal Gas Law (PV = nRT)", "İdeal Gaz Yasası (PV = nRT)" };
        spec.shortDesc = {
            "Solve for pressure, volume, moles or temperature using the ideal gas law.",
            "Basınç, hacim, mol sayısı ve sıcaklık arasında ideal gaz dönüşümü."
        };
        spec.keywords = { "ideal gas", "ideal gaz", "pv=nrt", "pvnrt", "pressure", "basinc", "volume", "hacim", "mol", "temperature", "sicaklik", "chemistry", "kimya" };
        spec.formulaHtml = {
            "<i>P</i> &middot; <i>V</i> = <i>n</i> &middot; <i>R</i> &middot; <i>T</i> &nbsp;&nbsp;&bull;&nbsp;&nbsp; "
            "<i>R</i> = 8.31446 J/(mol&middot;K) = 0.082057 L&middot;atm/(mol&middot;K)",
            "<i>P</i> &middot; <i>V</i> = <i>n</i> &middot; <i>R</i> &middot; <i>T</i> &nbsp;&nbsp;&bull;&nbsp;&nbsp; "
            "<i>R</i> = 8.31446 J/(mol&middot;K) = 0.082057 L&middot;atm/(mol&middot;K)"
        };
        spec.modes = {
            { "calc_P", { "Solve for Pressure (P)",    "Basınç (P) Hesapla" },   { "V", "n", "T" } },
            { "calc_V", { "Solve for Volume (V)",      "Hacim (V) Hesapla" },    { "P", "n", "T" } },
            { "calc_n", { "Solve for Moles (n)",       "Mol (n) Hesapla" },      { "P", "V", "T" } },
            { "calc_T", { "Solve for Temperature (T)", "Sıcaklık (T) Hesapla" }, { "P", "V", "n" } }
        };
        spec.inputs = {
            { "P", { "Pressure",    "Basınç" },     "P", UnitFamily::Pressure,    "atm", "1",    false, { "e.g. 1", "örn. 1" } },
            { "V", { "Volume",      "Hacim" },      "V", UnitFamily::Volume,      "L",   "22.4", false, { "e.g. 22.4", "örn. 22.4" } },
            { "n", { "Moles",       "Mol Sayısı" }, "n", UnitFamily::Moles,       "mol", "1",    false, { "e.g. 1", "örn. 1" } },
            { "T", { "Temperature", "Sıcaklık" },   "T", UnitFamily::Temperature, "°C",  "25",   false, { "e.g. 25", "örn. 25" } }
        };
        spec.outputs = {
            { "P", { "Pressure",    "Basınç" },     "P", UnitFamily::Pressure,    "" },
            { "V", { "Volume",      "Hacim" },      "V", UnitFamily::Volume,      "" },
            { "n", { "Moles",       "Mol Sayısı" }, "n", UnitFamily::Moles,       "" },
            { "T", { "Temperature", "Sıcaklık" },   "T", UnitFamily::Temperature, "°C" }
        };
        spec.compute = [](const QString& mode, const QMap<QString, double>& in, Lang lang) -> CalcResult {
            CalcResult res;
            double P = in.value("P", 0.0);
            double V_L = in.value("V", 0.0);
            double V_m3 = V_L * 1e-3;
            double n = in.value("n", 0.0);
            double T = in.value("T", 0.0);

            if (mode == "calc_P") {
                if (V_m3 <= 0 || T <= 0) { res.ok = false; res.errorMessage = trUi(lang, "Volume and Kelvin temperature must be > 0.", "Hacim ve Kelvin sıcaklığı > 0 olmalıdır."); return res; }
                P = (n * kGasR * T) / V_m3;
            } else if (mode == "calc_V") {
                if (P <= 0 || T <= 0) { res.ok = false; res.errorMessage = trUi(lang, "Pressure and Kelvin temperature must be > 0.", "Basınç ve Kelvin sıcaklığı > 0 olmalıdır."); return res; }
                V_m3 = (n * kGasR * T) / P;
                V_L = V_m3 * 1e3;
            } else if (mode == "calc_n") {
                if (T <= 0) { res.ok = false; res.errorMessage = trUi(lang, "Temperature must be above 0 K.", "Sıcaklık 0 K'den büyük olmalıdır."); return res; }
                n = (P * V_m3) / (kGasR * T);
            } else if (mode == "calc_T") {
                if (n <= 0) { res.ok = false; res.errorMessage = trUi(lang, "Moles must be greater than zero.", "Mol sayısı sıfırdan büyük olmalıdır."); return res; }
                T = (P * V_m3) / (n * kGasR);
            }

            res.baseValues["P"] = P;
            res.baseValues["V"] = V_L;
            res.baseValues["n"] = n;
            res.baseValues["T"] = T;
            return res;
        };
        registry.registerCalculator(spec);
    }

    // 2. Molarity Calculator (M = n / V)
    {
        CalculatorSpec spec;
        spec.id = QStringLiteral("chem_molarity");
        spec.category = EngineeringCategory::Chemical;
        spec.name = { "Molarity & Solution (M = n / V)", "Molarite & Çözelti (M = n / V)" };
        spec.shortDesc = {
            "Calculate solution molarity, solute moles or solution volume.",
            "Çözelti molaritesi, çözünen mol miktarı ve hacim hesaplaması."
        };
        spec.keywords = { "molarity", "molarite", "solution", "cozelti", "mol", "volume", "hacim", "concentration", "konsantrasyon", "chemistry", "kimya" };
        spec.formulaHtml = {
            "<i>M</i> = <i>n</i> / <i>V</i> &nbsp;&nbsp;&bull;&nbsp;&nbsp; <i>n</i> = <i>M</i> &middot; <i>V</i> &nbsp;&nbsp;&bull;&nbsp;&nbsp; <i>V</i> = <i>n</i> / <i>M</i>",
            "<i>M</i> = <i>n</i> / <i>V</i> &nbsp;&nbsp;&bull;&nbsp;&nbsp; <i>n</i> = <i>M</i> &middot; <i>V</i> &nbsp;&nbsp;&bull;&nbsp;&nbsp; <i>V</i> = <i>n</i> / <i>M</i>"
        };
        spec.modes = {
            { "calc_M", { "Solve for Molarity (M)", "Molarite (M) Hesapla" }, { "n", "V" } },
            { "calc_n", { "Solve for Moles (n)",    "Mol (n) Hesapla" },      { "M", "V" } },
            { "calc_V", { "Solve for Volume (V)",   "Hacim (V) Hesapla" },    { "M", "n" } }
        };
        spec.inputs = {
            { "M", { "Molarity", "Molarite" },   "M", UnitFamily::Molarity, "M",    "0.5", false, { "e.g. 0.5", "örn. 0.5" } },
            { "n", { "Moles",    "Mol Sayısı" }, "n", UnitFamily::Moles,    "mmol", "250", false, { "e.g. 250", "örn. 250" } },
            { "V", { "Volume",   "Hacim" },      "V", UnitFamily::Volume,   "mL",   "500", false, { "e.g. 500", "örn. 500" } }
        };
        spec.outputs = {
            { "M", { "Molarity", "Molarite" },   "M", UnitFamily::Molarity, "" },
            { "n", { "Moles",    "Mol Sayısı" }, "n", UnitFamily::Moles,    "" },
            { "V", { "Volume",   "Hacim" },      "V", UnitFamily::Volume,   "" }
        };
        spec.compute = [](const QString& mode, const QMap<QString, double>& in, Lang lang) -> CalcResult {
            CalcResult res;
            double M = in.value("M", 0.0);
            double n = in.value("n", 0.0);
            double V = in.value("V", 0.0);

            if (mode == "calc_M") {
                if (V <= 0) { res.ok = false; res.errorMessage = trUi(lang, "Volume must be greater than zero.", "Hacim sıfırdan büyük olmalıdır."); return res; }
                M = n / V;
            } else if (mode == "calc_n") {
                n = M * V;
            } else if (mode == "calc_V") {
                if (M <= 0) { res.ok = false; res.errorMessage = trUi(lang, "Molarity must be greater than zero.", "Molarite sıfırdan büyük olmalıdır."); return res; }
                V = n / M;
            }
            res.baseValues["M"] = M;
            res.baseValues["n"] = n;
            res.baseValues["V"] = V;
            return res;
        };
        registry.registerCalculator(spec);
    }
}
