export type Certificate = {
    name: string;
    issuer: string;
    date: string;
    href?: string;
};

export const certificatesIntro = "Courses and competitions";

export const certificates: Certificate[] = [
    { name: "NiCE Hack 2026", issuer: "Nanyang Technological University", date: "Sep 2026" },
    { name: "SIM-LSE Regional Data Analytics Challenge 2026, Singapore Finals", issuer: "Singapore Institute of Management", date: "Sep 2026" },
    { name: "Explore Automation Development with UiPath", issuer: "UiPath", date: "Oct 2025" },
    { name: "RoboCoder Competition, Top 10", issuer: "Temasek Polytechnic", date: "Nov 2024" },
    { name: "UX design, 4 courses", issuer: "Coursera", date: "Mar - Jul 2023" },
];