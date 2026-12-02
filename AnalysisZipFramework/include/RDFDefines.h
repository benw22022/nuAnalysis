#ifndef RDFDefines
#define RDFDefines

#include "ROOT/RDataFrame.hxx"
#include "ROOT/RVec.hxx"
#include "Math/Vector4D.h"
#include "Math/Vector3D.h"
#include <limits>
#include <type_traits>

struct FaserNuBox {
    /*Dimensions of the Faser NuBox*/
    static constexpr float x_min = -115;
    static constexpr float x_max = 135;
  
    static constexpr float y_min = -171;
    static constexpr float y_max = 129;
  
    static constexpr float z_min = -3000;
    static constexpr float z_max = -1950;
    
    static bool isInside(float x, float y, float z) {
        return (x > x_min && x < x_max) &&
               (y > y_min && y < y_max) &&
               (z > z_min && z < z_max);
    }
};

struct LeadBlock {
    /*Dimensions of the Lead Block*/
    static constexpr float x_min = -300;
    static constexpr float x_max = 300;
    static constexpr float y_min = -300;
    static constexpr float y_max = 300;
    static constexpr float z_min = -1769.65;
    static constexpr float z_max = -1619.65;

    static bool isInside(float x, float y, float z) {
        return (x > x_min && x < x_max) &&
               (y > y_min && y < y_max) &&
               (z > z_min && z < z_max);
    }
};

struct CaloNuPMT{

  static constexpr float z_min = -2928.0;
  static constexpr float z_max = -2812.0;

  static bool isInside(float x, float y, float z) {
    return z >= -2928.0 && z < -2812.0;
  //   return (z >= -2928.0 && z < -2812.0 && (
  //           (x >= -97.91311645507812 && x < 120.43096923828125 && 
  //            y >= -54.41746520996094 && y < 71.70346069335938) || 
  //           (x >= -96.42991638183594 && x < 13.852380752563477 && 
  //            y >= -170.28836059570312 && y < -48.13643264770508) || 
  //           (x >= 46.48868942260742 && x < 121.38538360595703 && 
  //            y >= -143.61448669433594 && y < -68.5560073852539)));
  }
};


using namespace ROOT::VecOps;

// Bounds-checked element access for RVec columns.
// Returns v[idx] if idx is a valid index, otherwise NaN.
// Every comparison with NaN is false, so any cut on the value fails, whatever the direction
// of the cut ("x > a" or "x < b") and whatever the column type.
// Integer columns are returned as double so that NaN can be represented: a sentinel such as
// -1 does not work for unsigned types (e.g. Track_nLayers is uint32, where -1 wraps to 4294967295).
// Use this whenever indexing a vector column (e.g. with LeadTrack_Idx or [0]) in a Define
// that is evaluated for every event, e.g. the passed_* flags in the eventID_pass tree.
template <typename T>
auto SafeAt(const RVec<T>& v, long idx) {
  using R = std::conditional_t<std::is_floating_point_v<T>, T, double>;
  if (idx >= 0 && idx < static_cast<long>(v.size())) return static_cast<R>(v[idx]);
  return std::numeric_limits<R>::quiet_NaN();
}

template<typename T>
RVec<T> DeltaTheta(const RVec<T>& theta1, const RVec<T>& theta2) {
  return DeltaPhi(theta1, theta2);
}

int nTruthMuons(RVec<int> pdgId) {
  int n = 0;
  for (int i(0); i < pdgId.size(); i++) {
    if (abs(pdgId[i]) == 13) n++;
  }
  return n;
}

double InvariantMass(double pt1, double eta1, double phi1, double mass1,
		     double pt2, double eta2, double phi2, double mass2) {


  ROOT::Math::PtEtaPhiMVector p1 (pt1, eta1, phi1, mass1);
  ROOT::Math::PtEtaPhiMVector p2 (pt2, eta2, phi2, mass2);

  return (p1 + p2).M();
}

double InvariantMassAlt(double px1, double py1, double pz1, double e1,
			double px2, double py2, double pz2, double e2) {


  ROOT::Math::PxPyPzEVector p1 (px1, py1, pz1, e1);
  ROOT::Math::PxPyPzEVector p2 (px2, py2, pz2, e2);

  return (p1 + p2).M();
}

double Max4(double v1 = 0, double v2 = 0, double v3 = 0, double v4 = 0) {
  RVec<double> vec = {v1, v2, v3, v4};
  return Max(vec);
}

template<typename T>
RVec<T> MaxFrom(RVec<T> v1, RVec<T> v2) {
  auto v = RVec<T>(v1.size());

  for (int i(0); i < v1.size(); i++) {
    v[i] = (v1[i] < v2[i]) ? v2[i] : v1[i]; 
  }

  return v;
}

double Radius(double x, double y) {
  return sqrt(x * x + y * y);
}

template<typename T>
RVec<T> Radius(RVec<T> x, RVec<T> y) {
  return sqrt(x * x + y * y);
}


// need to take into account sign of px and py when calculating phi. There is likely a less confusing way of doing this, but I (deion) tried several and couldn't get them to work 
double Phi(double px, double py) {
  return (-(3.1415/2.0)*(py/abs(py))+atan(-px/py)+3.1415);
}

template<typename T>
RVec<T> Phi(RVec<T> px, RVec<T> py) {
  return (-(3.1415/2.0)*(py/abs(py))+atan(-px/py)+3.1415);
}

// 
double Theta(double px, double py, double pz) {
  return atan(sqrt(px*px + py*py)/pz);
}

template<typename T>
RVec<T> Theta(RVec<T> px, RVec<T> py, RVec<T> pz) {
  return atan(sqrt(px*px + py*py)/pz);
}

template<typename T>
bool Contains(const RVec<T>& vec, const RVec<T>& targets) {
  for (const auto& v : vec) {
    for (const auto& t : targets) {
      if (v == t) return true;
    }
  }
  return false;
}

// template<typename T>
// RVec<T> Contains(RVec<T> vec, std::initializer_list<T> values) {
//   RVec<bool> res(values.size(), false);

//   for (int i(0); i < values.size(); i++) {
//     for (int j(0); j < vec.size(); j++) {
//       if (values[i] == vec[j]) {
//   res[i] = true;
//   break;
//       }
//     }
//   }

//   return res;
// }

template<typename T>
RVec<T> inFaserNuBox(RVec<T> x, RVec<T> y, RVec<T> z) {
  RVec<bool> res(x.size(), false);
  for (int i(0); i < x.size(); i++) {
    if (FaserNuBox::isInside(x[i], y[i], z[i])) {
      res[i] = true;
    }
  }

  return res;
}

template<typename T>
bool inFaserNuBox(T x, T y, T z) {
  return FaserNuBox::isInside(x, y, z);
}

template<typename T>
bool inLeadBlock(T x, T y, T z) {
  return LeadBlock::isInside(x, y, z);
}

template<typename T>
bool inCaloNuPMT(T x, T y, T z) {
  return CaloNuPMT::isInside(x, y, z);
}

template<typename T>
RVec<T> inLeadBlock(RVec<T> x, RVec<T> y, RVec<T> z) {
  RVec<bool> res(x.size(), false);
  for (int i(0); i < x.size(); i++) {
    if (LeadBlock::isInside(x[i], y[i], z[i])) {
      res[i] = true;
    }
  }
  return res;
}

template<typename T>
RVec<T> CountIf(RVec<T> vec, std::function<bool(T)> func) {
  RVec<bool> res(vec.size(), false);
  for (int i(0); i < vec.size(); i++) {
    if (func(vec[i])) {
      res[i] = true;
    }
  }
  return res;
}

bool CountIf(RVec<int> vec, std::function<bool(int)> func) {
  int count = 0;
  for (int i(0); i < vec.size(); i++) {
    if (func(vec[i])) {
      count++;
    }
  }
  return count;
}

template<typename T>
RVec<T> inCaloNuPMT(RVec<T> z) {
  RVec<bool> res(z.size(), false);
  for (int i(0); i < z.size(); i++) {
    if (CaloNuPMT::isInside(z[i])) {
      res[i] = true;
    }
  }
  return res;
}

template<typename T>
RVec<bool> RemoveDuplicates(RVec<T> vec, float eps = 1e-15) {
  
  
  RVec<bool> res(vec.size(), true);

  for (int i(0); i < vec.size(); i++) {
    for (int j(0); j < i; j++) { 
      if (abs(vec[i] - vec[j]) < eps) 
	res[i] = false;
    }
  }

  return res;
}

inline double Calo0_shift_2022_new(double x) {
  double a[65][2] = {{8725, 17.45679675234238}, {8728, 17.496335777918777}, {8729, 17.63803776642889}, {8730, 17.654380479104788}, {8731, 17.650583318646817}, {8733, 17.631308555994412}, {8736, 17.607767565863163}, {8749, 17.567369588301496}, {8752, 17.61641556907085}, {8775, 17.54526702885655}, {8777, 17.483952844101946}, {8784, 17.557893077592894}, {8798, 17.458144460326093}, {8799, 17.466342649289224}, {8804, 17.502451661692994}, {8834, 17.46370643345001}, {8837, 17.42554723228981}, {8841, 17.47498976839209}, {8843, 17.385179798252683}, {8846, 17.449667454910113}, {8847, 17.399818861977163}, {8848, 17.442496866541294}, {8850, 17.414584194514966}, {8906, 17.43847378078192}, {8908, 17.384929845870804}, {8912, 17.414992037607053}, {8913, 17.469594962807122}, {8915, 17.45168713305295}, {8916, 17.470834926784065}, {8917, 17.473007676248656}, {8926, 12.676870259785225}, {8930, 17.594860234077522}, {8934, 17.6143405808607}, {8943, 17.688351082447344}, {8944, 17.62315113828258}, {8945, 17.6882200632403}, {8947, 17.647202010068625}, {8948, 17.664007476604716}, {8949, 17.66488858746617}, {8950, 17.665905923756647}, {8952, 17.653987478256344}, {8955, 17.739086634186606}, {8969, 17.70427664075292}, {8970, 17.726667326715955}, {8972, 17.756725645274578}, {8975, 17.793125076743344}, {8977, 17.828907898159308}, {8981, 17.929757151304848}, {8985, 18.135015238312597}, {8987, 18.088624711338205}, {9058, 18.537945499347536}, {9060, 18.555846249084595}, {9063, 18.612556419220624}, {9069, 18.635464073475724}, {9072, 18.677659299439448}, {9073, 18.739962636944313}, {9092, 18.786793727584207}, {9094, 18.753015958144246}, {9148, 19.059115555974266}, {9163, 19.303417267222645}, {9166, 19.350734203526734}, {9176, 19.391432882756597}, {9181, 19.475184333329985}, {9183, 19.54947514832484}, {9188, 19.598854045651127}};
  int n = sizeof(a) / sizeof(a[0]);
  double result = 0;
  for (int i = 0; i < n; i++) {
    if (a[i][0] == x)
      result = a[i][1];
  }
  return result;
}

inline double Calo1_shift_2022_new(double x) {
  double a[65][2] = {{8725, 17.566660980639682}, {8728, 17.575243314316932}, {8729, 17.702301546302603}, {8730, 17.6679008860244}, {8731, 17.71812424354656}, {8733, 17.708902700353775}, {8736, 17.692273602052126}, {8749, 17.699994341300275}, {8752, 17.716106106085707}, {8775, 17.609010244012048}, {8777, 17.561580591040446}, {8784, 17.594388768423475}, {8798, 17.517552210585894}, {8799, 17.499994073431807}, {8804, 17.552693327758934}, {8834, 17.54822345991619}, {8837, 17.525478378177745}, {8841, 17.5688693920966}, {8843, 17.016762850820836}, {8846, 17.038892239539297}, {8847, 17.52300068887145}, {8848, 17.5047856467865}, {8850, 17.486196029930916}, {8906, 17.4791157545334}, {8908, 17.456164505799464}, {8912, 17.534691944981322}, {8913, 17.562283012896756}, {8915, 17.549770653651223}, {8916, 17.54941161406198}, {8917, 17.505332282941826}, {8926, 13.441362739299366}, {8930, 17.63911712024069}, {8934, 17.699989630723145}, {8943, 17.753066390093483}, {8944, 17.73726715354323}, {8945, 17.751875799048868}, {8947, 17.68535046145658}, {8948, 17.744454404507213}, {8949, 17.74116665655829}, {8950, 17.74974606491423}, {8952, 17.745944495689194}, {8955, 17.800921905956937}, {8969, 17.78548581856248}, {8970, 17.781219129634167}, {8972, 17.799981225737252}, {8975, 17.827244308461825}, {8977, 17.91803759400711}, {8981, 18.02920584980735}, {8985, 18.18340557316332}, {8987, 18.13662847296287}, {9058, 18.623534530837933}, {9060, 18.619084720213664}, {9063, 18.65375345291595}, {9069, 18.72876481561523}, {9072, 18.754611486698288}, {9073, 18.7979047641295}, {9092, 18.83726045895878}, {9094, 18.840141883845806}, {9148, 19.13800475254823}, {9163, 19.478086815380557}, {9166, 19.404411355262393}, {9176, 19.470956548045375}, {9181, 19.539025907124543}, {9183, 19.609992294669436}, {9188, 19.633608323342397}};
  int n = sizeof(a) / sizeof(a[0]);
  double result = 0;
  for (int i = 0; i < n; i++) {
    if (a[i][0] == x)
      result = a[i][1];
  }
  return result;
}

inline double Calo2_shift_2022_new(double x) {
  double a[65][2] = {{8725, 17.260051037127926}, {8728, 17.34178419428953}, {8729, 17.436766818148197}, {8730, 17.440509133894757}, {8731, 17.46872405296752}, {8733, 17.469441050686594}, {8736, 17.4184662325579}, {8749, 17.37906652057302}, {8752, 17.369873563517483}, {8775, 17.37786790487085}, {8777, 17.312774319385863}, {8784, 17.379447135136306}, {8798, 17.306512353993856}, {8799, 17.327325503404037}, {8804, 17.24775460577087}, {8834, 17.27458635549167}, {8837, 17.296331113331803}, {8841, 17.28719235843479}, {8843, 17.210154487431478}, {8846, 17.256140787908727}, {8847, 17.219405942357206}, {8848, 17.271552454248223}, {8850, 17.238991195583445}, {8906, 17.27218133170226}, {8908, 17.220177840498515}, {8912, 17.348387405738997}, {8913, 17.27772290562081}, {8915, 17.273267629141795}, {8916, 17.316362747852374}, {8917, 17.298153531577427}, {8926, 14.345154270898798}, {8930, 17.43223737392029}, {8934, 17.40380504981078}, {8943, 17.512558316630088}, {8944, 17.443420969831614}, {8945, 17.50263656969579}, {8947, 17.46122330823509}, {8948, 17.513161394569295}, {8949, 17.505644280099805}, {8950, 17.534804832349337}, {8952, 17.493818531844997}, {8955, 17.575386270805936}, {8969, 17.529982632822723}, {8970, 17.545073999451862}, {8972, 17.591679719265073}, {8975, 17.59417367476064}, {8977, 17.584701621716334}, {8981, 17.72338807687735}, {8985, 17.961003389406766}, {8987, 17.92949909913201}, {9058, 18.394419615372357}, {9060, 18.388263314333557}, {9063, 18.39841661267404}, {9069, 18.508309128011117}, {9072, 18.53409269153708}, {9073, 18.558016728854813}, {9092, 18.592882500462252}, {9094, 18.608904287285945}, {9148, 18.866776385273415}, {9163, 19.16912302789549}, {9166, 19.17724290137912}, {9176, 19.24554994037596}, {9181, 19.306735585143397}, {9183, 19.364539167214843}, {9188, 19.384730305940316}};
  int n = sizeof(a) / sizeof(a[0]);
  double result = 0;
  for (int i = 0; i < n; i++) {
    if (a[i][0] == x)
      result = a[i][1];
  }
  return result;
}

inline double Calo3_shift_2022_new(double x) {
  double a[65][2] = {{8725, 17.27239928349314}, {8728, 17.246373215742313}, {8729, 17.360910619826218}, {8730, 17.33629679015166}, {8731, 17.385998269707358}, {8733, 17.3830632054491}, {8736, 17.344057169137155}, {8749, 17.310356796687643}, {8752, 17.462877788566285}, {8775, 17.279683433190108}, {8777, 17.232052642366686}, {8784, 17.276819727061657}, {8798, 17.198690117099304}, {8799, 17.238998918234003}, {8804, 17.20172876594431}, {8834, 17.19967204878494}, {8837, 17.218063824249768}, {8841, 17.223443154165345}, {8843, 17.07628640801262}, {8846, 17.193792070126413}, {8847, 17.182110331398235}, {8848, 17.200213758511754}, {8850, 17.137795645080544}, {8906, 17.184814861390713}, {8908, 17.170821316261097}, {8912, 17.162338613270478}, {8913, 17.227901911506017}, {8915, 17.21717458476824}, {8916, 17.23266341490111}, {8917, 17.21768817696771}, {8926, 13.134534556878895}, {8930, 17.34507575926886}, {8934, 17.388556279022538}, {8943, 17.39187034954873}, {8944, 17.39979205121396}, {8945, 17.425969711415956}, {8947, 17.398229125022006}, {8948, 17.415483805906288}, {8949, 17.42175380357433}, {8950, 17.420902557057563}, {8952, 17.42048754394501}, {8955, 17.477383277964353}, {8969, 17.417569661838876}, {8970, 17.474159619898433}, {8972, 17.499567447066898}, {8975, 17.476003627085447}, {8977, 17.5753658139493}, {8981, 17.64561300580679}, {8985, 17.837351439732753}, {8987, 17.82599372342334}, {9058, 18.30226395988376}, {9060, 18.29687779146956}, {9063, 18.323935236229897}, {9069, 18.372314264007667}, {9072, 18.44065197286555}, {9073, 18.493989970659783}, {9092, 18.504062241894047}, {9094, 18.506331944356806}, {9148, 18.802905552990126}, {9163, 18.962789478446144}, {9166, 19.085925144593723}, {9176, 19.17014324108246}, {9181, 19.243103573879715}, {9183, 19.280994707424515}, {9188, 19.320738259150506}};
  int n = sizeof(a) / sizeof(a[0]);
  double result = 0;
  for (int i = 0; i < n; i++) {
    if (a[i][0] == x)
      result = a[i][1];
  }
  return result;
}

inline double Calo0_shift_2023_new(double x) {
  double a[73][2] = {{10555, 15.792728552898735}, {10601, 15.678762733185838}, {10604, 15.607840790145383}, {10605, 15.609879058279473}, {10615, 15.566226139884263}, {10693, 15.341730242323585}, {10694, 15.36050247823834}, {10695, 15.32078683378453}, {10698, 15.188945728998947}, {10699, 15.128714985165614}, {10700, 15.079980579285502}, {10701, 15.0419019222738}, {10729, 15.010292886679794}, {10732, 15.675426236934149}, {10733, 15.680119130265703}, {10738, 15.674132470113824}, {10743, 15.652755255463285}, {10775, 15.675270754788347}, {10792, 15.641878449998883}, {10794, 15.645786938383054}, {10796, 15.661649214260482}, {10829, 15.694198612308266}, {10847, 15.698134252600202}, {10849, 15.6781065268093}, {10857, 15.662943686112298}, {10859, 15.650851350634442}, {10881, 15.690268787547405}, {10884, 15.661027065401756}, {10888, 15.706729134533687}, {10921, 15.497777504662132}, {10928, 15.482103899006285}, {10955, 15.34622494637467}, {10956, 15.301605878250548}, {11038, 14.966424283989488}, {11041, 14.927479278892848}, {11068, 16.401603223549397}, {11070, 16.35756478403126}, {11079, 16.2428079366984}, {11081, 16.239449948799358}, {11082, 16.122602449476215}, {11086, 16.108794911921606}, {11088, 16.050797832720452}, {11089, 16.047255320350402}, {11093, 15.965455001630506}, {11096, 15.947561011479902}, {11098, 15.933647055347178}, {11127, 15.897704631916458}, {11156, 15.781311130156327}, {11208, 15.748223248791096}, {11211, 15.753083487858083}, {11212, 15.760875119955509}, {11213, 15.677293910810945}, {11243, 15.60464141882788}, {11519, 15.875574629736176}, {11523, 15.7993429482113}, {11527, 15.797855366512303}, {11528, 15.793451588434367}, {11583, 15.700993805673102}, {11584, 15.696050580811463}, {11585, 15.608142211666271}, {11586, 15.574093895572895}, {11589, 15.532058156080065}, {11590, 15.452654036986129}, {11595, 15.43318682760464}, {11596, 15.439718048411802}, {11597, 15.330094747672495}, {11599, 15.340671705901906}, {11602, 15.350914607580401}, {11613, 15.286543750827605}, {11630, 15.259827545262613}, {11700, 15.265694915048611}, {11701, 15.354105623651447}, {11703, 15.277598101906962}};
  int n = sizeof(a) / sizeof(a[0]);
  double result = 0;
  for (int i = 0; i < n; i++) {
    if (a[i][0] == x)
      result = a[i][1];
  }
  return result;
}

inline double Calo1_shift_2023_new(double x) {
  double a[73][2] = {{10555, 15.836306907102044}, {10601, 15.872976720715117}, {10604, 15.738101974590684}, {10605, 15.730450079606866}, {10615, 15.670344507323348}, {10693, 15.332153012006748}, {10694, 15.479449783482764}, {10695, 15.331602377426812}, {10698, 15.306507852829991}, {10699, 15.24182168777773}, {10700, 15.157554610391765}, {10701, 15.129402966069504}, {10729, 15.078022737765227}, {10732, 15.75696330666812}, {10733, 15.787866676059577}, {10738, 15.756688221295784}, {10743, 15.72760116278208}, {10775, 15.76946812198534}, {10792, 15.757613749762648}, {10794, 15.741943557145072}, {10796, 15.74632636646278}, {10829, 15.770308510571695}, {10847, 15.786520190602467}, {10849, 15.765107225148455}, {10857, 15.71626096538004}, {10859, 15.770601740968175}, {10881, 15.751338857362063}, {10884, 15.749807687233892}, {10888, 15.68913946829031}, {10921, 15.602799907344142}, {10928, 15.53070860402746}, {10955, 15.432650574022869}, {10956, 15.381936382946408}, {11038, 15.059957872496174}, {11041, 15.021619559287501}, {11068, 16.52276047643991}, {11070, 16.4915036748996}, {11079, 16.30945337797905}, {11081, 16.322271531742604}, {11082, 16.32820624878522}, {11086, 16.216154277081014}, {11088, 16.1248991336947}, {11089, 16.129805641399347}, {11093, 16.086321221012557}, {11096, 16.032565135622242}, {11098, 16.01817334316531}, {11127, 15.984429475998597}, {11156, 15.903228387178547}, {11208, 15.822501545961494}, {11211, 15.857942750266352}, {11212, 15.843076857838732}, {11213, 15.765087809268131}, {11243, 15.744646797898447}, {11519, 15.96175076396382}, {11523, 15.914232513710116}, {11527, 15.900367700221652}, {11528, 15.870183694902314}, {11583, 15.801522518603496}, {11584, 15.768158623723364}, {11585, 15.730500888688077}, {11586, 15.660150531800054}, {11589, 15.586004322361934}, {11590, 15.514419706158156}, {11595, 15.591398899553077}, {11596, 14.442859423972607}, {11597, 15.442871097656608}, {11599, 15.486904459422574}, {11602, 15.43981633566789}, {11613, 15.394561904804291}, {11630, 15.037829886280992}, {11700, 15.404227073094214}, {11701, 15.495450936287929}, {11703, 15.345613969370966}};
  int n = sizeof(a) / sizeof(a[0]);
  double result = 0;
  for (int i = 0; i < n; i++) {
    if (a[i][0] == x)
      result = a[i][1];
  }
  return result;
}

inline double Calo2_shift_2023_new(double x) {
  double a[73][2] = {{10555, 15.623480988034853}, {10601, 15.529179088520575}, {10604, 15.460782174939895}, {10605, 15.499992800645147}, {10615, 15.465170088188895}, {10693, 15.209889587358251}, {10694, 15.2100898633012}, {10695, 15.196072464247033}, {10698, 15.03883235062384}, {10699, 15.002451079299005}, {10700, 14.93926467843486}, {10701, 14.896471319488438}, {10729, 14.8032306957484}, {10732, 15.550610430473691}, {10733, 15.502289310985034}, {10738, 15.53054622673332}, {10743, 15.492229263572929}, {10775, 15.531454521115892}, {10792, 15.484081770475843}, {10794, 15.486922466481555}, {10796, 15.523829596757528}, {10829, 15.516114986843933}, {10847, 15.5426359756547}, {10849, 15.502172748285611}, {10857, 15.490009702414604}, {10859, 15.49283758237515}, {10881, 15.524092671655099}, {10884, 15.492955873406098}, {10888, 15.446796980185633}, {10921, 15.332123136723581}, {10928, 15.318224054315001}, {10955, 15.200550944916817}, {10956, 15.15116603643815}, {11038, 14.818948533853996}, {11041, 14.851924383090816}, {11068, 16.24792660919696}, {11070, 16.201780581545922}, {11079, 16.038405521697957}, {11081, 16.073995042147025}, {11082, 16.00572304801306}, {11086, 15.989443060072736}, {11088, 15.855238538719421}, {11089, 15.891126542100123}, {11093, 15.81967668703313}, {11096, 15.791299727678549}, {11098, 15.758475952189722}, {11127, 15.753799122084956}, {11156, 15.641837300552098}, {11208, 15.630351884818946}, {11211, 15.60502880531386}, {11212, 15.615867734089454}, {11213, 15.496788997970182}, {11243, 15.454089239999453}, {11519, 15.744203229637762}, {11523, 15.656737086058401}, {11527, 15.622323994525434}, {11528, 15.638892952644268}, {11583, 15.559750547698906}, {11584, 15.53267531432193}, {11585, 15.46874173215678}, {11586, 15.423767980769856}, {11589, 15.390513414379846}, {11590, 15.282817896592663}, {11595, 15.302963310525262}, {11596, 15.377837840602893}, {11597, 15.21467639893234}, {11599, 15.211569415604103}, {11602, 15.151843116836853}, {11613, 15.15525997433365}, {11630, 15.10477460894891}, {11700, 15.243732921075964}, {11701, 15.208854051515427}, {11703, 15.093267898201596}};
  int n = sizeof(a) / sizeof(a[0]);
  double result = 0;
  for (int i = 0; i < n; i++) {
    if (a[i][0] == x)
      result = a[i][1];
  }
  return result;
}

inline double Calo3_shift_2023_new(double x) {
  double a[73][2] = {{10555, 15.561638794156945}, {10601, 15.472390328083067}, {10604, 15.429969321836289}, {10605, 15.422264912482712}, {10615, 15.358538846627434}, {10693, 15.134060714425445}, {10694, 15.143502174340695}, {10695, 15.050260128747881}, {10698, 15.022466471970903}, {10699, 14.951400363828702}, {10700, 14.850770591147175}, {10701, 14.812882995968511}, {10729, 14.726669991512521}, {10732, 15.406858275323883}, {10733, 15.464598452816434}, {10738, 15.405488543932135}, {10743, 15.394594502764422}, {10775, 15.403756532363369}, {10792, 15.402245095163913}, {10794, 15.426673588564062}, {10796, 15.434337875129332}, {10829, 15.442817312369394}, {10847, 15.479375297291558}, {10849, 15.417136688702819}, {10857, 15.447368433010967}, {10859, 15.462907505543086}, {10881, 15.446847603595828}, {10884, 15.352866222811793}, {10888, 15.373514613191325}, {10921, 15.27921423761418}, {10928, 15.207842550210575}, {10955, 15.115156579748529}, {10956, 15.072620003485648}, {11038, 14.696531656037493}, {11041, 14.698830393016298}, {11068, 16.16258846406561}, {11070, 16.137203086702165}, {11079, 16.01088437556474}, {11081, 15.98193829386771}, {11082, 15.892243202155042}, {11086, 15.906681648767922}, {11088, 15.800974296619042}, {11089, 15.814482103832832}, {11093, 15.744000958126055}, {11096, 15.726993212759158}, {11098, 15.706447188407195}, {11127, 15.656482937855149}, {11156, 15.561789520805975}, {11208, 15.529461209862813}, {11211, 15.501527550424312}, {11212, 15.534272501252833}, {11213, 15.450425734135454}, {11243, 15.400394794341633}, {11519, 15.661718462298891}, {11523, 15.576428381943865}, {11527, 15.574811190404114}, {11528, 15.554246255412737}, {11583, 15.492627000057507}, {11584, 15.47396998184238}, {11585, 15.379126309861528}, {11586, 15.318923790443812}, {11589, 15.311587972249253}, {11590, 15.177209501553241}, {11595, 15.302832476026852}, {11596, 15.173752983085688}, {11597, 15.1215254124681}, {11599, 15.13383665762448}, {11602, 15.051774417797503}, {11613, 15.076729772653412}, {11630, 15.017893548067754}, {11700, 15.168094925904978}, {11701, 15.10406807694521}, {11703, 15.026793115895615}};
  int n = sizeof(a) / sizeof(a[0]);
  double result = 0;
  for (int i = 0; i < n; i++) {
    if (a[i][0] == x)
      result = a[i][1];
  }
  return result;
}


template<typename T>
int getNeutrinoInteractionType(RVec<int> truth_pdg, RVec<T> truth_dec_z, RVec<T> truth_prod_z) {
  // interaction type: 0=NC, 1=CCnue, 2=CCnumu, 3=CCnutau, 4=CCnuebar, 5=CCnumubar, 6=CCnutaubar, -1=unknown
  int interaction_type = -1;
  int nu_pdg = truth_pdg[0];
  double nu_dec_z = truth_dec_z[0];

  // Check if the neutrino is a charged current interaction by looking for a charged lepton in the decay products that matches the neutrino flavor
  for (size_t i = 1; i < truth_pdg.size(); ++i) {
    
    if (truth_prod_z[i] == nu_dec_z && abs(truth_pdg[i]) == abs(nu_pdg) - 1) {

      switch (nu_pdg) {
        case 12:  // nue
          interaction_type = 1;
          break;
        case 14:  // numu
          interaction_type = 2;
          break;
        case 16:  // nutau
          interaction_type = 3;
          break;
        case -12: // nuebar
          interaction_type = 4;
          break;
        case -14: // numubar
          interaction_type = 5;
          break;
        case -16: // nutaubar
          interaction_type = 6;
          break;
        return interaction_type;
      }
    // If no charged lepton is found, check if it's a neutral current interaction by checking if the decay products include a neutrino of the same flavor
    }
    else if (truth_prod_z[i] == nu_dec_z && truth_pdg[i] == nu_pdg) {
      interaction_type = 0; // NC interaction
      break;
    }
  }
  return interaction_type;
}

bool isCharmHadron(int pdg) {
  // Charmed mesons have PDG codes in the range 400-499, and charmed baryons have PDG codes in the range 4000-4999. Exclude eta_c and J/psi from list (they are ccbar so not considered charmed).
  return ((pdg >= 400 && pdg < 500) || (pdg >= 4000 && pdg < 5000)) && (pdg != 441) && (pdg != 443);
}


// template<typename T>
bool containsCharmedHadron(RVec<int> truth_pdg) {
  bool isCharmEvent = false;
  for (size_t i = 0; i < truth_pdg.size(); ++i) {
    int pdg = abs(truth_pdg[i]);
    // Charmed mesons have PDG codes in the range 400-499, and charmed baryons have PDG codes in the range 4000-4999. Exclude eta_c and J/psi from list (they are ccbar so not considered charmed).
    if (isCharmHadron(pdg)) {
      isCharmEvent = true;
      break;
    }
  }
  return isCharmEvent;
}

template<typename T>
int countCharmedMuonTracks(RVec<int> t_pdg, RVec<int> t_pdg_parent, RVec<T> t_truthHitRatio) {
  int nCharmMatchedMuons = 0;
  for (size_t i = 0; i < t_pdg.size(); ++i) {
    if (abs(t_pdg[i]) == 13 && isCharmHadron(abs(t_pdg_parent[i])) && t_truthHitRatio[i] > 0.5) {
      nCharmMatchedMuons++;
    }
  }
  return nCharmMatchedMuons;
}

template<typename T>
int countMuonTracks(RVec<int> t_pdg, RVec<T> t_truthHitRatio) {
  int nMatchedMuons = 0;
  for (size_t i = 0; i < t_pdg.size(); ++i) {
    if (abs(t_pdg[i]) == 13 && t_truthHitRatio[i] > 0.5) {
      nMatchedMuons++;
    }
  }
  return nMatchedMuons;
}

double getTrackClosestApproach(RVec<double> X_atVetoNu, RVec<double> Y_atVetoNu, RVec<double> ThetaX_atVetoNu, RVec<double> ThetaY_atVetoNu) {

  if (X_atVetoNu.size() < 2 || Y_atVetoNu.size() < 2 || ThetaX_atVetoNu.size() < 2 || ThetaY_atVetoNu.size() < 2) {
    // Not enough tracks to calculate closest approach
    return std::nan("Not enough tracks");
  }

  double t1_thetax = ThetaX_atVetoNu[0];
  double t1_thetay = ThetaY_atVetoNu[0];
  double t1_z = -3112.0;
  double t1_x = X_atVetoNu[0];
  double t1_y = Y_atVetoNu[0];
  
  double t2_thetax = ThetaX_atVetoNu[1];
  double t2_thetay = ThetaY_atVetoNu[1];
  double t2_z = -3112.0;
  double t2_x = X_atVetoNu[1];
  double t2_y = Y_atVetoNu[1];

  // Calculate the closest approach in z between the two tracks
  double t1_cross_t2_i = tan(t1_thetay) - tan(t2_thetay);
  double t1_cross_t2_j = tan(t2_thetax) - tan(t1_thetax);
  double t1_cross_t2_k = tan(t1_thetax) * tan(t2_thetay) - tan(t2_thetax) * tan(t1_thetay);

  double t1_cross_t2_mag = pow(t1_cross_t2_i * t1_cross_t2_i + t1_cross_t2_j * t1_cross_t2_j + t1_cross_t2_k * t1_cross_t2_k, 0.5);
  if (t1_cross_t2_mag == 0) {
    // The tracks are parallel, return the average z position
    return std::nan("Tracks are parallel");
  }

  double t1_dot_t1 = 1 + tan(t1_thetax) * tan(t1_thetax) + tan(t1_thetay) * tan(t1_thetay);
  double t2_dot_t2 = 1 + tan(t2_thetax) * tan(t2_thetax) + tan(t2_thetay) * tan(t2_thetay);
  double t1_dot_t2 = 1 + tan(t1_thetax) * tan(t2_thetax) + tan(t1_thetay) * tan(t2_thetay);

  double dx = t2_x - t1_x;
  double dy = t2_y - t1_y;
  double dz = t2_z - t1_z;

  // double t1_dot_d = dx * tan(t1_thetax) + dy * tan(t1_thetay) + dz;
  // double t2_dot_d = dx * tan(t2_thetax) + dy * tan(t2_thetay) + dz;

  double d = abs(t1_cross_t2_i * dx + t1_cross_t2_j * dy + t1_cross_t2_k * dz) / abs(t1_cross_t2_mag);

  return d;
}

RVec<double> getTrackcCAVars(double X_atVetoNu1, double Y_atVetoNu1, double ThetaX_atVetoNu1, double ThetaY_atVetoNu1,
                            double X_atVetoNu2, double Y_atVetoNu2, double ThetaX_atVetoNu2, double ThetaY_atVetoNu2) {

  double t1_thetax = ThetaX_atVetoNu1;
  double t1_thetay = ThetaY_atVetoNu1;
  double t1_z = -3112.0;
  double t1_x = X_atVetoNu1;
  double t1_y = Y_atVetoNu1;
  
  double t2_thetax = ThetaX_atVetoNu2;
  double t2_thetay = ThetaY_atVetoNu2;
  double t2_z = -3112.0;
  double t2_x = X_atVetoNu2;
  double t2_y = Y_atVetoNu2;

  double wx = t1_x - t2_x;
  double wy = t1_y - t2_y;
  double wz = t1_z - t2_z;

  double a = 1 + tan(t1_thetax) * tan(t1_thetax) + tan(t1_thetay) * tan(t1_thetay);
  double c = 1 + tan(t2_thetax) * tan(t2_thetax) + tan(t2_thetay) * tan(t2_thetay);
  double b = 1 + tan(t1_thetax) * tan(t2_thetax) + tan(t1_thetay) * tan(t2_thetay);
  double e = wx * tan(t1_thetax) + wy * tan(t1_thetay) + wz;
  double f = wx * tan(t2_thetax) + wy * tan(t2_thetay) + wz;

  double den = a*c - b*b;
  if (fabs(den) < 1e-12) return RVec<double>{NAN, NAN, NAN};
  
  double s = (b*f - c*e) / (a*c - b*b);
  double t = (a*f - b*e) / (a*c - b*b);
  
  double c0_x = t1_x + s * tan(t1_thetax);
  double c0_y = t1_y + s * tan(t1_thetay);
  double c0_z = t1_z + s;

  double c1_x = t2_x + t * tan(t2_thetax);
  double c1_y = t2_y + t * tan(t2_thetay);
  double c1_z = t2_z + t;

  double average_z = (c0_z + c1_z) / 2;
  double abs_z = abs(c0_z - c1_z);
  double distance = sqrt(pow(c0_x - c1_x, 2) + pow(c0_y - c1_y, 2) + pow(c0_z - c1_z, 2));

  RVec<double> result;
  
  result.push_back(average_z);
  result.push_back(abs_z);
  result.push_back(distance);

  return result;
}

/* Compute reconstructed pseudorapidity (η) from track positions and crossing angle. */
double getRecoPseudorapidity(double Track_X_atVetoStation2, double Track_Y_atVetoStation2, double Track_X_atVetoNu, double Track_Y_atVetoNu, double crossingAngle) {
  
  double avgX = (Track_X_atVetoStation2 + Track_X_atVetoNu) / 2.0;
  double avgY = (Track_Y_atVetoStation2 + Track_Y_atVetoNu) / 2.0;

  double z_distance_mm = 480e3; // distance from IP1 to FASER in mm
  
  double los_offset = crossingAngle * 1e-6 * z_distance_mm; // Convert microradians to radians and multiply by distance in mm

  double arg = pow((pow(avgX, 2) + pow(avgY - los_offset - 12.3, 2)), 0.5) / z_distance_mm;

  if (abs(arg) > 1) return std::nan("Invalid pseudorapidity");

  return -log(tan(arg / 2.0));
}


#endif

