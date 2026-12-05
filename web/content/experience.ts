export type Job = {
    role: string;
    org: string;
    dates: string;
    kind: string;
    summary: string;
    tags?: string[];
};

export const experienceIntro =
    "Robot fleet integration, then a Windows meeting app, both at CBM";

export const jobs: Job[] = [
    {
        role: "Application Developer Intern",
        org: "CBM Pte Ltd",
        dates: "Mar - Aug 2026",
        kind: "Internship",
        summary:
            "Connected the company's existing task management system to Open-RMF. Tasks travel over MQTT to robots in a Gazebo simulation, which carry them out and report progress back.",
        tags: ["ROS 2 Humble", "Open-RMF", "Gazebo", "MQTT"],
    },
    {
        role: "Short-term contract",
        org: "CBM Pte Ltd",
        dates: "Aug - Oct 2026",
        kind: "Contract",
        summary:
            "Built a Windows meeting note-taker with one teammate, on top of the open-source TalkTrack app. It transcribes and summarises meetings on the computer itself.",
        tags: ["Python"],
    },
];