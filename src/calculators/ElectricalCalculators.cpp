#include "ElectricalCalculators.h"
#include "CalculatorRegistry.h"

#include <cmath>

static constexpr double kPi = 3.14159265358979323846;

void registerElectricalCalculators(CalculatorRegistry& registry) {
    // 1. LC / LCR Resonance Frequency
    {
        CalculatorSpec spec;
        spec.id = QStringLiteral("elec_lcr_resonance");
        spec.category = EngineeringCategory::Electrical;
        spec.name = { "LC / LCR Resonance Frequency", "LC / LCR Rezonans Frekansı" };
        spec.shortDesc = {
            "Series & parallel LC/LCR resonance f₀, Q factor, -3 dB bandwidth and reactance.",
            "Seri ve paralel LC/LCR devrelerinde f₀, Q faktörü, bant genişliği (BW) ve reaktans."
        };
        spec.keywords = {
            "lcr", "lc", "rlc", "resonance", "rezonans", "frequency", "frekans",
            "inductor", "bobin", "inductance", "induktans", "capacitor", "kondansator",
            "capacitance", "kapasitans", "q factor", "q faktoru", "bandwidth", "bant genisligi"
        };
        spec.formulaHtml = {
            "<div>"
            "<b>Resonance:</b> &nbsp; <i>f</i><sub>0</sub> = 1 / (2&pi;&radic;(<i>L</i>&middot;<i>C</i>)) &nbsp;&nbsp;&bull;&nbsp;&nbsp; "
            "<i>&omega;</i><sub>0</sub> = 1 / &radic;(<i>L</i>&middot;<i>C</i>) &nbsp;&nbsp;&bull;&nbsp;&nbsp; "
            "<i>Z</i><sub>0</sub> = &radic;(<i>L</i> / <i>C</i>)"
            "</div>"
            "<div style='margin-top:5px;'>"
            "<b>Quality &amp; BW:</b> &nbsp; Series <i>Q</i> = <i>Z</i><sub>0</sub> / <i>R</i> &nbsp;&nbsp;&bull;&nbsp;&nbsp; "
            "Parallel <i>Q</i> = <i>R</i> / <i>Z</i><sub>0</sub> &nbsp;&nbsp;&bull;&nbsp;&nbsp; "
            "<i>BW</i> = <i>f</i><sub>0</sub> / <i>Q</i>"
            "</div>",

            "<div>"
            "<b>Rezonans:</b> &nbsp; <i>f</i><sub>0</sub> = 1 / (2&pi;&radic;(<i>L</i>&middot;<i>C</i>)) &nbsp;&nbsp;&bull;&nbsp;&nbsp; "
            "<i>&omega;</i><sub>0</sub> = 1 / &radic;(<i>L</i>&middot;<i>C</i>) &nbsp;&nbsp;&bull;&nbsp;&nbsp; "
            "<i>Z</i><sub>0</sub> = &radic;(<i>L</i> / <i>C</i>)"
            "</div>"
            "<div style='margin-top:5px;'>"
            "<b>Kalite &amp; BW:</b> &nbsp; Seri <i>Q</i> = <i>Z</i><sub>0</sub> / <i>R</i> &nbsp;&nbsp;&bull;&nbsp;&nbsp; "
            "Paralel <i>Q</i> = <i>R</i> / <i>Z</i><sub>0</sub> &nbsp;&nbsp;&bull;&nbsp;&nbsp; "
            "<i>BW</i> = <i>f</i><sub>0</sub> / <i>Q</i>"
            "</div>"
        };
        spec.modes = {
            { "series",   { "Series LCR / LC Circuit",   "Seri LCR / LC Devresi" },   {} },
            { "parallel", { "Parallel LCR / LC Circuit", "Paralel LCR / LC Devresi" }, {} }
        };
        spec.inputs = {
            { "L", { "Inductance", "İndüktans" },  "L", UnitFamily::Inductance,  "µH", "100", false, { "e.g. 100", "örn. 100" } },
            { "C", { "Capacitance", "Kapasitans" }, "C", UnitFamily::Capacitance, "nF", "10",  false, { "e.g. 10", "örn. 10" } },
            { "R", { "Resistance (Optional)", "Direnç (Opsiyonel)" }, "R", UnitFamily::Resistance, "Ω", "10", true, { "Blank/0 = Ideal LC", "Boş/0 = İdeal LC" } }
        };
        spec.outputs = {
            { "f0", { "Resonant Frequency",      "Rezonans Frekansı" },      "f₀",        UnitFamily::Frequency,        "" },
            { "w0", { "Angular Frequency",       "Açısal Frekans" },         "ω₀",        UnitFamily::AngularFrequency, "" },
            { "T0", { "Period",                  "Periyot" },                "T₀",        UnitFamily::Time,             "" },
            { "Z0", { "Characteristic Impedance","Karakteristik Empedans" }, "Z₀",        UnitFamily::Resistance,       "" },
            { "XL", { "Resonant Reactance",      "Rezonans Reaktansı" },     "X_L = X_C", UnitFamily::Resistance,       "" },
            { "Q",  { "Quality Factor",          "Kalite Faktörü" },         "Q",         UnitFamily::None,             "" },
            { "BW", { "Bandwidth (-3 dB)",       "Bant Genişliği (-3 dB)" }, "BW",        UnitFamily::Frequency,        "" },
            { "f1", { "Lower Cutoff Frequency",  "Alt Kesim Frekansı" },     "f₁",        UnitFamily::Frequency,        "" },
            { "f2", { "Upper Cutoff Frequency",  "Üst Kesim Frekansı" },     "f₂",        UnitFamily::Frequency,        "" }
        };
        spec.compute = [](const QString& mode, const QMap<QString, double>& in, Lang lang) -> CalcResult {
            CalcResult res;
            const double L = in.value("L", 0.0);
            const double C = in.value("C", 0.0);
            const double R = in.value("R", 0.0);

            if (L <= 0.0 || C <= 0.0) {
                res.ok = false;
                res.errorMessage = trUi(lang,
                    "Inductance (L) and Capacitance (C) must be greater than zero.",
                    "İndüktans (L) ve Kapasitans (C) sıfırdan büyük olmalıdır.");
                return res;
            }
            if (R < 0.0) {
                res.ok = false;
                res.errorMessage = trUi(lang, "Resistance (R) cannot be negative.", "Direnç (R) negatif olamaz.");
                return res;
            }

            const double w0 = 1.0 / std::sqrt(L * C);
            const double f0 = w0 / (2.0 * kPi);
            const double T0 = 1.0 / f0;
            const double Z0 = std::sqrt(L / C);

            res.baseValues["f0"] = f0;
            res.baseValues["w0"] = w0;
            res.baseValues["T0"] = T0;
            res.baseValues["Z0"] = Z0;
            res.baseValues["XL"] = Z0;

            if (R > 0.0) {
                const double Q = (mode == "parallel") ? (R / Z0) : (Z0 / R);
                const double BW = f0 / Q;
                const double term = std::sqrt(1.0 + 1.0 / (4.0 * Q * Q));
                res.baseValues["Q"]  = Q;
                res.baseValues["BW"] = BW;
                res.baseValues["f1"] = f0 * (term - 1.0 / (2.0 * Q));
                res.baseValues["f2"] = f0 * (term + 1.0 / (2.0 * Q));
            } else {
                res.textValues["Q"]  = trUi(lang, "∞ (Ideal LC)", "∞ (İdeal LC)");
                res.textValues["BW"] = trUi(lang, "0 Hz (Ideal LC)", "0 Hz (İdeal LC)");
                res.textValues["f1"] = QStringLiteral("-");
                res.textValues["f2"] = QStringLiteral("-");
                res.note = trUi(lang,
                    "No resistance entered — calculated ideal (lossless) LC resonance.",
                    "Direnç girilmediği için ideal (kayıpsız) LC rezonansı hesaplandı.");
            }
            return res;
        };
        registry.registerCalculator(spec);
    }

    // 2. Ohm's Law & Power
    {
        CalculatorSpec spec;
        spec.id = QStringLiteral("elec_ohm_power");
        spec.category = EngineeringCategory::Electrical;
        spec.name = { "Ohm's Law & Power", "Ohm Kanunu & Güç Hesaplayıcı" };
        spec.shortDesc = {
            "Compute voltage, current, resistance and power from any two known values.",
            "Bilinen iki elektriksel büyüklükten V, I, R ve P değerlerini hesaplar."
        };
        spec.keywords = { "ohm", "voltage", "gerilim", "volt", "current", "akim", "ampere", "amper", "resistance", "direnc", "power", "guc", "watt" };
        spec.formulaHtml = {
            "<i>V</i> = <i>I</i> &middot; <i>R</i> &nbsp;&nbsp;&bull;&nbsp;&nbsp; "
            "<i>P</i> = <i>V</i> &middot; <i>I</i> = <i>I</i><sup>2</sup> &middot; <i>R</i> = <i>V</i><sup>2</sup> / <i>R</i>",
            "<i>V</i> = <i>I</i> &middot; <i>R</i> &nbsp;&nbsp;&bull;&nbsp;&nbsp; "
            "<i>P</i> = <i>V</i> &middot; <i>I</i> = <i>I</i><sup>2</sup> &middot; <i>R</i> = <i>V</i><sup>2</sup> / <i>R</i>"
        };
        spec.modes = {
            { "VR", { "Voltage (V) & Resistance (R) Known", "Gerilim (V) & Direnç (R) Biliniyor" }, { "V", "R" } },
            { "VI", { "Voltage (V) & Current (I) Known",    "Gerilim (V) & Akım (I) Biliniyor" },   { "V", "I" } },
            { "IR", { "Current (I) & Resistance (R) Known", "Akım (I) & Direnç (R) Biliniyor" },    { "I", "R" } },
            { "PR", { "Power (P) & Resistance (R) Known",   "Güç (P) & Direnç (R) Biliniyor" },     { "P", "R" } },
            { "PV", { "Power (P) & Voltage (V) Known",      "Güç (P) & Gerilim (V) Biliniyor" },    { "P", "V" } }
        };
        spec.inputs = {
            { "V", { "Voltage", "Gerilim" },   "V", UnitFamily::Voltage,    "V",  "12",  false, { "e.g. 12", "örn. 12" } },
            { "I", { "Current", "Akım" },      "I", UnitFamily::Current,    "mA", "250", false, { "e.g. 250", "örn. 250" } },
            { "R", { "Resistance", "Direnç" }, "R", UnitFamily::Resistance, "Ω",  "470", false, { "e.g. 470", "örn. 470" } },
            { "P", { "Power", "Güç" },         "P", UnitFamily::Power,      "W",  "5",   false, { "e.g. 5", "örn. 5" } }
        };
        spec.outputs = {
            { "V", { "Voltage", "Gerilim" },   "V", UnitFamily::Voltage,    "" },
            { "I", { "Current", "Akım" },      "I", UnitFamily::Current,    "" },
            { "R", { "Resistance", "Direnç" }, "R", UnitFamily::Resistance, "" },
            { "P", { "Power", "Güç" },         "P", UnitFamily::Power,      "" }
        };
        spec.compute = [](const QString& mode, const QMap<QString, double>& in, Lang lang) -> CalcResult {
            CalcResult res;
            double V = 0, I = 0, R = 0, P = 0;

            if (mode == "VR") {
                V = in.value("V"); R = in.value("R");
                if (R <= 0) { res.ok = false; res.errorMessage = trUi(lang, "Resistance must be greater than zero.", "Direnç sıfırdan büyük olmalıdır."); return res; }
                I = V / R; P = V * I;
            } else if (mode == "VI") {
                V = in.value("V"); I = in.value("I");
                if (I == 0) { res.ok = false; res.errorMessage = trUi(lang, "Current cannot be zero.", "Akım sıfır olamaz."); return res; }
                R = V / I; P = V * I;
            } else if (mode == "IR") {
                I = in.value("I"); R = in.value("R");
                if (R < 0) { res.ok = false; res.errorMessage = trUi(lang, "Resistance cannot be negative.", "Direnç negatif olamaz."); return res; }
                V = I * R; P = V * I;
            } else if (mode == "PR") {
                P = in.value("P"); R = in.value("R");
                if (P < 0 || R <= 0) { res.ok = false; res.errorMessage = trUi(lang, "Power ≥ 0 and Resistance > 0 required.", "Güç ≥ 0 ve Direnç > 0 olmalıdır."); return res; }
                I = std::sqrt(P / R); V = I * R;
            } else if (mode == "PV") {
                P = in.value("P"); V = in.value("V");
                if (V == 0) { res.ok = false; res.errorMessage = trUi(lang, "Voltage cannot be zero.", "Gerilim sıfır olamaz."); return res; }
                I = P / V; R = V / I;
            }

            res.baseValues["V"] = V;
            res.baseValues["I"] = I;
            res.baseValues["R"] = R;
            res.baseValues["P"] = P;
            return res;
        };
        registry.registerCalculator(spec);
    }

    // 3. Voltage Divider
    {
        CalculatorSpec spec;
        spec.id = QStringLiteral("elec_voltage_divider");
        spec.category = EngineeringCategory::Electrical;
        spec.name = { "Voltage Divider", "Gerilim Bölücü (Voltage Divider)" };
        spec.shortDesc = {
            "Unloaded or loaded (R_L) resistive divider output, current, power and R_th.",
            "Yüksüz veya yüklü (R_L) dirençli gerilim bölücü çıkışı, akım ve güç kayıpları."
        };
        spec.keywords = { "voltage divider", "gerilim bolucu", "divider", "bolucu", "vout", "vin", "thevenin", "resistor", "direnc" };
        spec.formulaHtml = {
            "<i>V</i><sub>out</sub> = <i>V</i><sub>in</sub> &middot; <i>R</i><sub>2,eq</sub> / (<i>R</i><sub>1</sub> + <i>R</i><sub>2,eq</sub>) "
            "&nbsp;&nbsp;&bull;&nbsp;&nbsp; <i>R</i><sub>2,eq</sub> = <i>R</i><sub>2</sub> &parallel; <i>R</i><sub>L</sub> "
            "&nbsp;&nbsp;&bull;&nbsp;&nbsp; <i>R</i><sub>th</sub> = <i>R</i><sub>1</sub> &parallel; <i>R</i><sub>2</sub>",
            "<i>V</i><sub>out</sub> = <i>V</i><sub>in</sub> &middot; <i>R</i><sub>2,eş</sub> / (<i>R</i><sub>1</sub> + <i>R</i><sub>2,eş</sub>) "
            "&nbsp;&nbsp;&bull;&nbsp;&nbsp; <i>R</i><sub>2,eş</sub> = <i>R</i><sub>2</sub> &parallel; <i>R</i><sub>L</sub> "
            "&nbsp;&nbsp;&bull;&nbsp;&nbsp; <i>R</i><sub>th</sub> = <i>R</i><sub>1</sub> &parallel; <i>R</i><sub>2</sub>"
        };
        spec.inputs = {
            { "Vin", { "Input Voltage", "Giriş Gerilimi" },         "V_in", UnitFamily::Voltage,    "V",  "12", false, { "e.g. 12", "örn. 12" } },
            { "R1",  { "Top Resistor", "Üst Direnç" },              "R₁",   UnitFamily::Resistance, "kΩ", "10", false, { "e.g. 10", "örn. 10" } },
            { "R2",  { "Bottom Resistor", "Alt Direnç" },           "R₂",   UnitFamily::Resistance, "kΩ", "10", false, { "e.g. 10", "örn. 10" } },
            { "RL",  { "Load Resistor (Opt.)", "Yük Direnci (Ops.)" }, "R_L", UnitFamily::Resistance, "kΩ", "", true, { "Blank = Unloaded", "Boş = Yüksüz" } }
        };
        spec.outputs = {
            { "Vout",  { "Output Voltage", "Çıkış Gerilimi" },             "V_out", UnitFamily::Voltage,    "" },
            { "ratio", { "Division Ratio (Vout/Vin)", "Bölme Oranı" },     "k",     UnitFamily::None,       "" },
            { "Itot",  { "Total Current", "Toplam Akım" },                 "I_tot", UnitFamily::Current,    "" },
            { "PR1",   { "R₁ Power Dissipation", "R₁ Güç Kaybı" },         "P_R1",  UnitFamily::Power,      "" },
            { "PR2",   { "R₂ Power Dissipation", "R₂ Güç Kaybı" },         "P_R2",  UnitFamily::Power,      "" },
            { "Rth",   { "Thevenin Resistance", "Thevenin Eşdeğer Direnci" }, "R_th", UnitFamily::Resistance, "" }
        };
        spec.compute = [](const QString&, const QMap<QString, double>& in, Lang lang) -> CalcResult {
            CalcResult res;
            const double Vin = in.value("Vin", 0.0);
            const double R1  = in.value("R1", 0.0);
            const double R2  = in.value("R2", 0.0);
            const double RL  = in.value("RL", 0.0);

            if (R1 <= 0.0 || R2 <= 0.0) {
                res.ok = false;
                res.errorMessage = trUi(lang, "R₁ and R₂ must be greater than zero.", "R₁ ve R₂ sıfırdan büyük olmalıdır.");
                return res;
            }
            if (RL < 0.0) {
                res.ok = false;
                res.errorMessage = trUi(lang, "Load resistance cannot be negative.", "Yük direnci negatif olamaz.");
                return res;
            }

            const double R2eff = (RL > 0.0) ? (R2 * RL) / (R2 + RL) : R2;
            const double ratio = R2eff / (R1 + R2eff);
            const double Vout  = Vin * ratio;
            const double Itot  = Vin / (R1 + R2eff);

            res.baseValues["Vout"]  = Vout;
            res.baseValues["ratio"] = ratio;
            res.baseValues["Itot"]  = Itot;
            res.baseValues["PR1"]   = Itot * Itot * R1;
            res.baseValues["PR2"]   = (Vout * Vout) / R2;
            res.baseValues["Rth"]   = (R1 * R2) / (R1 + R2);
            return res;
        };
        registry.registerCalculator(spec);
    }

    // 4. RC / RL Filter & Time Constant
    {
        CalculatorSpec spec;
        spec.id = QStringLiteral("elec_rc_rl_filter");
        spec.category = EngineeringCategory::Electrical;
        spec.name = { "RC / RL Filter & Time Constant", "RC / RL Filtre & Zaman Sabiti" };
        spec.shortDesc = {
            "First-order RC/RL cutoff frequency f_c, time constant τ, settling time & phase.",
            "1. dereceden RC/RL filtrelerinde kesim frekansı f_c, zaman sabiti τ, kazanç ve faz."
        };
        spec.keywords = { "rc", "rl", "filter", "filtre", "cutoff", "kesim", "time constant", "zaman sabiti", "tau", "low pass", "high pass" };
        spec.formulaHtml = {
            "<div><b>RC:</b> &nbsp; <i>f</i><sub>c</sub> = 1 / (2&pi;<i>RC</i>), &nbsp; <i>&tau;</i> = <i>R</i>&middot;<i>C</i> &nbsp;&nbsp;&bull;&nbsp;&nbsp; "
            "<b>RL:</b> &nbsp; <i>f</i><sub>c</sub> = <i>R</i> / (2&pi;<i>L</i>), &nbsp; <i>&tau;</i> = <i>L</i> / <i>R</i></div>"
            "<div style='margin-top:5px;'><b>Low-Pass @ <i>f</i>:</b> &nbsp; |<i>H</i>| = 1 / &radic;(1 + (<i>f</i> / <i>f</i><sub>c</sub>)<sup>2</sup>), &nbsp; "
            "<i>&phi;</i> = &minus;arctan(<i>f</i> / <i>f</i><sub>c</sub>)</div>",

            "<div><b>RC:</b> &nbsp; <i>f</i><sub>c</sub> = 1 / (2&pi;<i>RC</i>), &nbsp; <i>&tau;</i> = <i>R</i>&middot;<i>C</i> &nbsp;&nbsp;&bull;&nbsp;&nbsp; "
            "<b>RL:</b> &nbsp; <i>f</i><sub>c</sub> = <i>R</i> / (2&pi;<i>L</i>), &nbsp; <i>&tau;</i> = <i>L</i> / <i>R</i></div>"
            "<div style='margin-top:5px;'><b>Alçak Geçiren @ <i>f</i>:</b> &nbsp; |<i>H</i>| = 1 / &radic;(1 + (<i>f</i> / <i>f</i><sub>c</sub>)<sup>2</sup>), &nbsp; "
            "<i>&phi;</i> = &minus;arctan(<i>f</i> / <i>f</i><sub>c</sub>)</div>"
        };
        spec.modes = {
            { "rc", { "RC Filter (Resistor & Capacitor)", "RC Filtre (Direnç & Kapasitör)" }, { "R", "C", "f" } },
            { "rl", { "RL Filter (Resistor & Inductor)",  "RL Filtre (Direnç & İndüktör)" },  { "R", "L", "f" } }
        };
        spec.inputs = {
            { "R", { "Resistance", "Direnç" },                "R", UnitFamily::Resistance,  "kΩ",  "10",  false, { "e.g. 10", "örn. 10" } },
            { "C", { "Capacitance", "Kapasitans" },           "C", UnitFamily::Capacitance, "nF",  "100", false, { "e.g. 100", "örn. 100" } },
            { "L", { "Inductance", "İndüktans" },             "L", UnitFamily::Inductance,  "mH",  "10",  false, { "e.g. 10", "örn. 10" } },
            { "f", { "Test Frequency (Opt.)", "Test Frekansı (Ops.)" }, "f", UnitFamily::Frequency, "kHz", "", true, { "For gain & phase", "Kazanç/faz için" } }
        };
        spec.outputs = {
            { "fc",     { "Cutoff Frequency (-3 dB)", "Kesim Frekansı (-3 dB)" }, "f_c",  UnitFamily::Frequency,        "" },
            { "wc",     { "Angular Cutoff",           "Açısal Kesim Frekansı" },  "ω_c",  UnitFamily::AngularFrequency, "" },
            { "tau",    { "Time Constant",            "Zaman Sabiti" },           "τ",    UnitFamily::Time,             "" },
            { "t5",     { "Settling Time (99.3%)",    "Yerleşme Süresi (%99.3)" },"5τ",   UnitFamily::Time,             "" },
            { "gainDb", { "Low-Pass Gain",            "Alçak Geçiren Kazanç" },   "G_LP", UnitFamily::Decibel,          "dB" },
            { "phase",  { "Phase Shift (LP)",         "Faz Kayması (LP)" },       "φ_LP", UnitFamily::Angle,            "°" }
        };
        spec.compute = [](const QString& mode, const QMap<QString, double>& in, Lang lang) -> CalcResult {
            CalcResult res;
            const double R = in.value("R", 0.0);
            const double f = in.value("f", 0.0);
            double tau = 0.0;

            if (R <= 0.0) {
                res.ok = false;
                res.errorMessage = trUi(lang, "Resistance must be greater than zero.", "Direnç sıfırdan büyük olmalıdır.");
                return res;
            }
            if (mode == "rl") {
                const double L = in.value("L", 0.0);
                if (L <= 0.0) { res.ok = false; res.errorMessage = trUi(lang, "Inductance must be greater than zero.", "İndüktans sıfırdan büyük olmalıdır."); return res; }
                tau = L / R;
            } else {
                const double C = in.value("C", 0.0);
                if (C <= 0.0) { res.ok = false; res.errorMessage = trUi(lang, "Capacitance must be greater than zero.", "Kapasitans sıfırdan büyük olmalıdır."); return res; }
                tau = R * C;
            }

            const double wc = 1.0 / tau;
            const double fc = wc / (2.0 * kPi);

            res.baseValues["fc"]  = fc;
            res.baseValues["wc"]  = wc;
            res.baseValues["tau"] = tau;
            res.baseValues["t5"]  = 5.0 * tau;

            if (f > 0.0) {
                const double ratio = f / fc;
                const double mag = 1.0 / std::sqrt(1.0 + ratio * ratio);
                res.baseValues["gainDb"] = 20.0 * std::log10(mag);
                res.baseValues["phase"]  = -std::atan(ratio) * 180.0 / kPi;
            } else {
                res.textValues["gainDb"] = QStringLiteral("-3.01 dB (@ f_c)");
                res.textValues["phase"]  = QStringLiteral("-45° (@ f_c)");
            }
            return res;
        };
        registry.registerCalculator(spec);
    }

    // 5. Reactance & RLC Impedance (@ f)
    {
        CalculatorSpec spec;
        spec.id = QStringLiteral("elec_reactance_impedance");
        spec.category = EngineeringCategory::Electrical;
        spec.name = { "Reactance & RLC Impedance (@ f)", "Reaktans & RLC Empedans (@ f)" };
        spec.shortDesc = {
            "Inductive & capacitive reactance X_L, X_C, impedance |Z|, phase angle and power factor.",
            "Belirli bir frekansta X_L, X_C, toplam empedans |Z|, faz açısı ve güç faktörü."
        };
        spec.keywords = { "impedance", "empedans", "reactance", "reaktans", "xl", "xc", "phase", "faz", "rlc", "ac" };
        spec.formulaHtml = {
            "<div><i>X</i><sub>L</sub> = 2&pi;<i>fL</i> &nbsp;&nbsp;&bull;&nbsp;&nbsp; <i>X</i><sub>C</sub> = 1 / (2&pi;<i>fC</i>)</div>"
            "<div style='margin-top:5px;'><b>Series:</b> &nbsp; |<i>Z</i>| = &radic;(<i>R</i><sup>2</sup> + (<i>X</i><sub>L</sub> &minus; <i>X</i><sub>C</sub>)<sup>2</sup>), &nbsp; "
            "<i>&phi;</i> = atan2(<i>X</i><sub>L</sub> &minus; <i>X</i><sub>C</sub>, <i>R</i>)</div>",

            "<div><i>X</i><sub>L</sub> = 2&pi;<i>fL</i> &nbsp;&nbsp;&bull;&nbsp;&nbsp; <i>X</i><sub>C</sub> = 1 / (2&pi;<i>fC</i>)</div>"
            "<div style='margin-top:5px;'><b>Seri:</b> &nbsp; |<i>Z</i>| = &radic;(<i>R</i><sup>2</sup> + (<i>X</i><sub>L</sub> &minus; <i>X</i><sub>C</sub>)<sup>2</sup>), &nbsp; "
            "<i>&phi;</i> = atan2(<i>X</i><sub>L</sub> &minus; <i>X</i><sub>C</sub>, <i>R</i>)</div>"
        };
        spec.modes = {
            { "series",   { "Series RLC Impedance",   "Seri RLC Empedans" },   {} },
            { "parallel", { "Parallel RLC Impedance", "Paralel RLC Empedans" }, {} }
        };
        spec.inputs = {
            { "f", { "Frequency",   "Frekans" },    "f", UnitFamily::Frequency,   "kHz", "10",  false, { "e.g. 10", "örn. 10" } },
            { "R", { "Resistance",  "Direnç" },     "R", UnitFamily::Resistance,  "Ω",   "100", true,  { "0 = None", "0 = Yok" } },
            { "L", { "Inductance",  "İndüktans" },  "L", UnitFamily::Inductance,  "mH",  "1",   true,  { "0 = None", "0 = Yok" } },
            { "C", { "Capacitance", "Kapasitans" }, "C", UnitFamily::Capacitance, "nF",  "100", true,  { "0 = None", "0 = Yok" } }
        };
        spec.outputs = {
            { "XL",  { "Inductive Reactance",  "İndüktif Reaktans" },  "X_L",    UnitFamily::Resistance, "" },
            { "XC",  { "Capacitive Reactance", "Kapasitif Reaktans" }, "X_C",    UnitFamily::Resistance, "" },
            { "Z",   { "Total Impedance",      "Toplam Empedans" },    "|Z|",    UnitFamily::Resistance, "" },
            { "phi", { "Phase Angle",          "Faz Açısı" },          "φ",      UnitFamily::Angle,      "°" },
            { "pf",  { "Power Factor",         "Güç Faktörü" },        "cos(φ)", UnitFamily::None,       "" }
        };
        spec.compute = [](const QString& mode, const QMap<QString, double>& in, Lang lang) -> CalcResult {
            CalcResult res;
            const double f = in.value("f", 0.0);
            const double R = in.value("R", 0.0);
            const double L = in.value("L", 0.0);
            const double C = in.value("C", 0.0);

            if (f <= 0.0) {
                res.ok = false;
                res.errorMessage = trUi(lang, "Frequency must be greater than zero.", "Frekans sıfırdan büyük olmalıdır.");
                return res;
            }

            const double w = 2.0 * kPi * f;
            const double XL = (L > 0.0) ? (w * L) : 0.0;
            const double XC = (C > 0.0) ? (1.0 / (w * C)) : 0.0;

            if (L > 0.0) res.baseValues["XL"] = XL;
            else res.textValues["XL"] = QStringLiteral("0 Ω (L=0)");

            if (C > 0.0) res.baseValues["XC"] = XC;
            else res.textValues["XC"] = QStringLiteral("∞ (C=0)");

            if (mode == "parallel") {
                const double G  = (R > 0.0) ? (1.0 / R) : 0.0;
                const double BL = (L > 0.0) ? (-1.0 / XL) : 0.0;
                const double BC = (C > 0.0) ? (1.0 / XC) : 0.0;
                const double B  = BC + BL;
                const double Y  = std::hypot(G, B);
                if (Y <= 0.0) {
                    res.ok = false;
                    res.errorMessage = trUi(lang, "At least one element (R, L, or C) must be positive.", "En az bir eleman (R, L veya C) pozitif olmalıdır.");
                    return res;
                }
                const double rad = -std::atan2(B, G);
                res.baseValues["Z"]   = 1.0 / Y;
                res.baseValues["phi"] = rad * 180.0 / kPi;
                res.baseValues["pf"]  = std::cos(rad);
            } else {
                const double X   = XL - XC;
                const double Z   = std::hypot(R, X);
                const double rad = std::atan2(X, R);
                res.baseValues["Z"]   = Z;
                res.baseValues["phi"] = rad * 180.0 / kPi;
                res.baseValues["pf"]  = (Z > 0.0) ? std::cos(rad) : 1.0;
            }
            return res;
        };
        registry.registerCalculator(spec);
    }

    // 6. LED Series Resistor
    {
        CalculatorSpec spec;
        spec.id = QStringLiteral("elec_led_resistor");
        spec.category = EngineeringCategory::Electrical;
        spec.name = { "LED Series Resistor", "LED Seri Direnç Hesaplayıcı" };
        spec.shortDesc = {
            "Current-limiting resistor value and safe power rating for single or series LEDs.",
            "Tek veya seri bağlı LED'ler için akım sınırlama direnci ve güvenli güç seçimi."
        };
        spec.keywords = { "led", "resistor", "direnc", "current limiting", "akim sinirlama", "vf", "if" };
        spec.formulaHtml = {
            "<i>R</i> = (<i>V</i><sub>s</sub> &minus; <i>N</i>&middot;<i>V</i><sub>f</sub>) / <i>I</i><sub>f</sub> "
            "&nbsp;&nbsp;&bull;&nbsp;&nbsp; <i>P</i><sub>R</sub> = (<i>V</i><sub>s</sub> &minus; <i>N</i>&middot;<i>V</i><sub>f</sub>) &middot; <i>I</i><sub>f</sub>",
            "<i>R</i> = (<i>V</i><sub>s</sub> &minus; <i>N</i>&middot;<i>V</i><sub>f</sub>) / <i>I</i><sub>f</sub> "
            "&nbsp;&nbsp;&bull;&nbsp;&nbsp; <i>P</i><sub>R</sub> = (<i>V</i><sub>s</sub> &minus; <i>N</i>&middot;<i>V</i><sub>f</sub>) &middot; <i>I</i><sub>f</sub>"
        };
        spec.inputs = {
            { "Vs", { "Supply Voltage",     "Kaynak Gerilimi" },    "V_s", UnitFamily::Voltage, "V",    "5",   false, { "e.g. 5", "örn. 5" } },
            { "Vf", { "LED Forward Voltage","LED İleri Gerilimi" }, "V_f", UnitFamily::Voltage, "V",    "2.0", false, { "Red ~2V, White ~3.2V", "Kırmızı ~2V, Beyaz ~3.2V" } },
            { "If", { "LED Forward Current","LED Çalışma Akımı" },  "I_f", UnitFamily::Current, "mA",   "20",  false, { "e.g. 20", "örn. 20" } },
            { "N",  { "LEDs in Series",     "Seri LED Sayısı" },    "N",   UnitFamily::Count,   "pcs",  "1",   false, { "e.g. 1", "örn. 1" } }
        };
        spec.outputs = {
            { "R",    { "Required Resistance",        "Gerekli Seri Direnç" },       "R",     UnitFamily::Resistance, "" },
            { "PR",   { "Resistor Power Dissipation", "Direnç Güç Harcaması" },      "P_R",   UnitFamily::Power,      "" },
            { "Prec", { "Recommended Rating (2×)",    "Önerilen Direnç Gücü (2×)" }, "P_rec", UnitFamily::Power,      "" },
            { "Ptot", { "Total Circuit Power",        "Toplam Devre Gücü" },         "P_tot", UnitFamily::Power,      "" }
        };
        spec.compute = [](const QString&, const QMap<QString, double>& in, Lang lang) -> CalcResult {
            CalcResult res;
            const double Vs = in.value("Vs", 0.0);
            const double Vf = in.value("Vf", 0.0);
            const double If = in.value("If", 0.0);
            const double N  = in.value("N", 1.0);

            if (If <= 0.0 || N < 1.0) {
                res.ok = false;
                res.errorMessage = trUi(lang, "LED current > 0 and LED count ≥ 1 required.", "LED akımı > 0 ve LED sayısı ≥ 1 olmalıdır.");
                return res;
            }
            const double Vr = Vs - N * Vf;
            if (Vr <= 0.0) {
                res.ok = false;
                res.errorMessage = trUi(lang,
                    "Supply voltage (V_s) must exceed total LED drop (N·V_f).",
                    "Kaynak gerilimi (V_s), toplam LED geriliminden (N·V_f) büyük olmalıdır.");
                return res;
            }

            const double PR = Vr * If;
            res.baseValues["R"]    = Vr / If;
            res.baseValues["PR"]   = PR;
            res.baseValues["Prec"] = 2.0 * PR;
            res.baseValues["Ptot"] = Vs * If;
            return res;
        };
        registry.registerCalculator(spec);
    }

    // 7. Decibel (dB) Converter
    {
        CalculatorSpec spec;
        spec.id = QStringLiteral("elec_db_converter");
        spec.category = EngineeringCategory::Electrical;
        spec.name = { "Decibel (dB) Gain Converter", "Desibel (dB) Kazanç Dönüştürücü" };
        spec.shortDesc = {
            "Convert quickly between voltage/current ratio, power ratio and decibels (dB).",
            "Gerilim/akım oranı, güç oranı ve dB değerleri arasında hızlı dönüşüm."
        };
        spec.keywords = { "db", "decibel", "desibel", "gain", "kazanc", "attenuation", "zayiflatma", "log" };
        spec.formulaHtml = {
            "<i>G</i><sub>dB</sub> = 20&middot;log<sub>10</sub>(<i>V</i><sub>2</sub> / <i>V</i><sub>1</sub>) "
            "= 10&middot;log<sub>10</sub>(<i>P</i><sub>2</sub> / <i>P</i><sub>1</sub>)",
            "<i>G</i><sub>dB</sub> = 20&middot;log<sub>10</sub>(<i>V</i><sub>2</sub> / <i>V</i><sub>1</sub>) "
            "= 10&middot;log<sub>10</sub>(<i>P</i><sub>2</sub> / <i>P</i><sub>1</sub>)"
        };
        spec.modes = {
            { "v_to_db", { "Voltage / Current Ratio → dB", "Gerilim / Akım Oranı → dB" }, { "ratio" } },
            { "p_to_db", { "Power Ratio → dB",             "Güç Oranı → dB" },            { "ratio" } },
            { "db_to_r", { "dB → Voltage & Power Ratio",   "dB → Gerilim ve Güç Oranı" }, { "db" } }
        };
        spec.inputs = {
            { "ratio", { "Ratio (Output / Input)", "Oran (Çıkış / Giriş)" }, "A",  UnitFamily::None,    "-",  "10", false, { "e.g. 10", "örn. 10" } },
            { "db",    { "Decibel Value",          "Desibel Değeri" },       "dB", UnitFamily::Decibel, "dB", "20", false, { "e.g. 20", "örn. 20" } }
        };
        spec.outputs = {
            { "db",     { "Decibel",               "Desibel" },            "G_dB", UnitFamily::Decibel, "dB" },
            { "vRatio", { "Voltage / Current Ratio","Gerilim/Akım Oranı" }, "A_v",  UnitFamily::None,    "" },
            { "pRatio", { "Power Ratio",           "Güç Oranı" },          "A_p",  UnitFamily::None,    "" }
        };
        spec.compute = [](const QString& mode, const QMap<QString, double>& in, Lang lang) -> CalcResult {
            CalcResult res;
            if (mode == "db_to_r") {
                const double db = in.value("db", 0.0);
                res.baseValues["db"]     = db;
                res.baseValues["vRatio"] = std::pow(10.0, db / 20.0);
                res.baseValues["pRatio"] = std::pow(10.0, db / 10.0);
            } else if (mode == "p_to_db") {
                const double r = in.value("ratio", 0.0);
                if (r <= 0.0) { res.ok = false; res.errorMessage = trUi(lang, "Ratio must be greater than zero.", "Oran sıfırdan büyük olmalıdır."); return res; }
                res.baseValues["db"]     = 10.0 * std::log10(r);
                res.baseValues["pRatio"] = r;
                res.baseValues["vRatio"] = std::sqrt(r);
            } else {
                const double r = in.value("ratio", 0.0);
                if (r <= 0.0) { res.ok = false; res.errorMessage = trUi(lang, "Ratio must be greater than zero.", "Oran sıfırdan büyük olmalıdır."); return res; }
                res.baseValues["db"]     = 20.0 * std::log10(r);
                res.baseValues["vRatio"] = r;
                res.baseValues["pRatio"] = r * r;
            }
            return res;
        };
        registry.registerCalculator(spec);
    }
}
